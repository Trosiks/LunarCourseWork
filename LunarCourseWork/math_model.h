#pragma once
#include <cmath>
#include <vector>
#include <iostream>
#include <algorithm>
#include <limits>

const double PI = 3.14159265358979323846;
const double MU = 4.903e12;
const double RM = 1738000.0;
const double TV = 14.0;
const double DT = 0.1;
const double MKONSTR = 615.0;
const double EPS_R = 1e-5;
const double EPS_THETA = 1e-10; 
const double EPS_V = 1e-7; 
const double EPS_EXTR = 1e-2; 

struct State {
    double x, y, Vx, Vy, m;
    double loss_control = 0.0, loss_gravity = 0.0;
};
struct Params {
    double W, P1, P2, h, t1, t2, theta_dot1, theta_2, m0;
};
inline double speed(const State& s) { return std::hypot(s.Vx, s.Vy); }
inline double radius(const State& s) { return std::hypot(s.x, RM + s.y); }
inline double getTheta(double t, const Params& p) {
    if (t <= TV) return PI / 2;
    if (t <= p.t1) return PI / 2 + p.theta_dot1 * (t - TV);
    if (t < p.t2) return 0.0;
    return p.theta_2;
}
inline double getThrust(double t, const Params& p) {
    if (t < p.t1) return p.P1;
    if (t < p.t2) return 0.0;
    return p.P2;
}
inline int phase_at(double t, const Params& p) {
    return t < TV ? 0 : t < p.t1 ? 1 : t < p.t2 ? 2 : 3;
}
inline State derivatives(const State& s, double t, const Params& p, int phase) {
    double theta = phase == 0 ? PI / 2 : phase == 1 ? PI / 2 + p.theta_dot1 * (t - TV) : p.theta_2;
    double thrust = phase == 2 ? 0.0 : phase == 3 ? p.P2 : p.P1;
    double r = radius(s), V = speed(s);
    double gx = -MU * s.x / (r * r * r), gy = -MU * (RM + s.y) / (r * r * r);
    double ca = V > 1e-12 ? (std::cos(theta) * s.Vx + std::sin(theta) * s.Vy) / V : 1.0;
    ca = (std::max)(-1.0, (std::min)(1.0, ca));
    double grav = V > 1e-12 ? -(gx * s.Vx + gy * s.Vy) / V : -gy;
    return { s.Vx,s.Vy,thrust / s.m * std::cos(theta) + gx,
            thrust / s.m * std::sin(theta) + gy,-thrust / p.W,thrust / s.m * (1 - ca),grav };
}
inline State derivatives(const State& s, double t, const Params& p) { return derivatives(s, t, p, phase_at(t, p)); }
inline State add_step(const State& s, const State& k, double d) {
    return { s.x + d * k.x,s.y + d * k.y,s.Vx + d * k.Vx,s.Vy + d * k.Vy,s.m + d * k.m,
            s.loss_control + d * k.loss_control,s.loss_gravity + d * k.loss_gravity };
}
inline void RK4Step(State& s, double& t, double dt, const Params& p, int phase) {
    State k1 = derivatives(s, t, p, phase);
    State k2 = derivatives(add_step(s, k1, dt / 2), t + dt / 2, p, phase);
    State k3 = derivatives(add_step(s, k2, dt / 2), t + dt / 2, p, phase);
    State k4 = derivatives(add_step(s, k3, dt), t + dt, p, phase);
    s = add_step(s, k1, dt / 6); s = add_step(s, k2, dt / 3);
    s = add_step(s, k3, dt / 3); s = add_step(s, k4, dt / 6); t += dt;
}
inline void RK4Step(State& s, double& t, double dt, const Params& p) { RK4Step(s, t, dt, p, phase_at(t, p)); }
inline double invalid_cost() { return std::numeric_limits<double>::quiet_NaN(); }
inline bool valid_state(const State& s) {
    return std::isfinite(s.x) && std::isfinite(s.y) && std::isfinite(s.Vx) && std::isfinite(s.Vy) &&
        std::isfinite(s.m) && s.m > 0 && radius(s) >= RM - 1e-6;
}
inline double integrate(const Params& p, State& s, double& t_end,
    std::vector<State>* trajectory = nullptr, std::vector<double>* time_history = nullptr, double dt = DT) {
    double t = 0.0; t_end = 0.0;
    if (trajectory) trajectory->clear(); if (time_history) time_history->clear();
    if (!(p.W > 0 && p.P1 > 0 && p.P2 > 0 && p.m0 > 0 && p.h > 0 && p.t1 > TV && p.t2 > p.t1 && p.t2 < 10000 && dt>0)) return invalid_cost();
    const double Vk = std::sqrt(MU / (RM + p.h));
    const double limits[] = { TV,p.t1,p.t2,10000.0 };
    auto save = [&]() {if (trajectory) trajectory->push_back(s); if (time_history) time_history->push_back(t); };
    save();
    for (int phase = 0; phase < 4; ++phase) {
        if (phase == 3 && speed(s) >= Vk) return invalid_cost();
        while (t < limits[phase]) {
            double d = (std::min)(dt, limits[phase] - t);
            double thrust = phase == 2 ? 0.0 : phase == 3 ? p.P2 : p.P1;
            if (s.m - thrust * d / p.W <= 0)return invalid_cost();
            State next = s; double tn = t;
            RK4Step(next, tn, d, p, phase);
            if (!valid_state(next)) return invalid_cost();
            if (phase == 3 && speed(next) >= Vk) {
                double lo = 0, hi = d;
                for (int j = 0; j < 42; ++j) {
                    double mid = (lo + hi) / 2, tm = t; State q = s;
                    RK4Step(q, tm, mid, p, phase);
                    if (speed(q) < Vk) lo = mid; else hi = mid;
                }
                RK4Step(s, t, (lo + hi) / 2, p, phase); save(); t_end = t;
                if (std::abs(speed(s) - Vk) > EPS_V) return invalid_cost();
                return p.m0 - s.m;
            }
            s = next; t = tn;
            if (std::abs(t - limits[phase]) < 1e-9) t = limits[phase];
            save();
        }
    }
    t_end = t; return invalid_cost();
}
inline void residuals(const State& s, double h, double& dr, double& dtheta) {
    dr = radius(s) - (RM + h);
    dtheta = std::atan2(s.x * s.Vx + (RM + s.y) * s.Vy, (RM + s.y) * s.Vx - s.x * s.Vy);
}
inline double calcMass(const Params& p) {
    State s = { 0,0,0,0,p.m0 }; double t_end;
    return integrate(p, s, t_end);
}
inline bool evaluate_bvp(const Params& p, double& dr, double& dtheta, double* cost = nullptr) {
    State s = { 0,0,0,0,p.m0 }; double t_end;
    double g = integrate(p, s, t_end);
    if (!std::isfinite(g)) return false;
    residuals(s, p.h, dr, dtheta); if (cost) *cost = g;
    return std::isfinite(dr) && std::isfinite(dtheta);
}
inline bool solveBVP(Params& p, int max_iters = 50) {
    const double h1 = 1e-7, h2 = 1e-6;
    for (int iter = 0; iter < max_iters; ++iter) {
        double r, a; if (!evaluate_bvp(p, r, a)) return false;
        if (std::abs(r) < EPS_R && std::abs(a) < EPS_THETA) return true;
        Params p1 = p, p2 = p; p1.theta_dot1 += h1; p2.theta_2 += h2;
        double r1, a1, r2, a2;
        if (!evaluate_bvp(p1, r1, a1) || !evaluate_bvp(p2, r2, a2)) return false;
        double J11 = (r1 - r) / h1 / 1e5, J12 = (r2 - r) / h2 / 1e5, J21 = (a1 - a) / h1, J22 = (a2 - a) / h2;
        double det = J11 * J22 - J12 * J21;
        if (!std::isfinite(det) || std::abs(det) < 1e-14) return false;
        double d1 = -(J22 * r / 1e5 - J12 * a) / det, d2 = -(-J21 * r / 1e5 + J11 * a) / det;
        bool accepted = false;
        for (double scale = 1; scale >= 1.0 / 16384; scale *= 0.5) {
            Params q = p; q.theta_dot1 += scale * d1; q.theta_2 += scale * d2;
            double rn, an;
            if (evaluate_bvp(q, rn, an) && std::hypot(rn / 1e5, an) < std::hypot(r / 1e5, a)) { p = q; accepted = true; break; }
        }
        if (!accepted) return false;
    }
    double r, a; return evaluate_bvp(p, r, a) && std::abs(r) < EPS_R && std::abs(a) < EPS_THETA;
}
inline bool find_initial_guess(Params& p) {
    Params trial = p;
    if (solveBVP(trial)) { p = trial; return true; }
    double best = 1e99; Params best_p = p;
    std::cout << "  Grid search...\n";
    for (double t1 = 200; t1 <= 650; t1 += 50) for (double t2 = t1 + 100; t2 <= 1600; t2 += 100) {
        Params q = p; q.t1 = t1; q.t2 = t2;
        if (!solveBVP(q, 30))continue;
        double g = calcMass(q); if (std::isfinite(g) && g > 0 && g < best) { best = g; best_p = q; }
    }
    if (best == 1e99)return false;
    p = best_p; return true;
}
inline double objective(Params& p) { return solveBVP(p) ? calcMass(p) : invalid_cost(); }
inline double offset_cost(const Params& p, double d1, double d2) {
    Params q = p; q.t1 += d1; q.t2 += d2; return objective(q);
}
struct OptInfo { double gradient = 0, hmin = 0, hmax = 0, diff_step = 0, diff_step2 = 0; int iterations = 0; bool converged = false; };
inline bool local_derivatives(const Params& p, double g, double d1, double d2, double& g1, double& g2, double& H11, double& H22, double& H12) {
    double a = offset_cost(p, d1, 0), b = offset_cost(p, -d1, 0), c = offset_cost(p, 0, d2), e = offset_cost(p, 0, -d2);
    double pp = offset_cost(p, d1, d2), pm = offset_cost(p, d1, -d2), mp = offset_cost(p, -d1, d2), mm = offset_cost(p, -d1, -d2);
    if (!(std::isfinite(a) && std::isfinite(b) && std::isfinite(c) && std::isfinite(e) && std::isfinite(pp) && std::isfinite(pm) && std::isfinite(mp) && std::isfinite(mm)))return false;
    g1 = (a - b) / (2 * d1); g2 = (c - e) / (2 * d2);
    H11 = (a - 2 * g + b) / (d1 * d1); H22 = (c - 2 * g + e) / (d2 * d2); H12 = (pp - pm - mp + mm) / (4 * d1 * d2); return true;
}
inline void refine_t1(Params& p, double& g) {
    const Params base = p;
    double lo = -.1, hi = .1;
    const double ratio = (std::sqrt(5.0) - 1.0) / 2.0;
    auto cost = [&](double d) {Params q = base; q.t1 += d; double v = objective(q); if (!std::isfinite(v))return std::numeric_limits<double>::infinity(); if (v < g) { g = v; p = q; }return v; };
    double x = hi - ratio * (hi - lo), y = lo + ratio * (hi - lo), fx = cost(x), fy = cost(y);
    for (int i = 0; i < 32; ++i) { if (fx <= fy) { hi = y; y = x; fy = fx; x = hi - ratio * (hi - lo); fx = cost(x); } else { lo = x; x = y; fx = fy; y = lo + ratio * (hi - lo); fy = cost(y); } }
}
inline bool optimize(Params& p, OptInfo* info = nullptr, bool verbose = true) {
    double g = objective(p); if (!std::isfinite(g))return false;
    double alpha = .01; const double C1 = .6, C2 = 2.;
    const double stages[] = { .5,.05,.01 };
    OptInfo result;
    for (double d : stages) {
        alpha = (std::max)(alpha, 1e-10);
        for (int iter = 0; iter < 100; ++iter) {
            double g1, g2, A, B, C;
            if (!local_derivatives(p, g, d, d, g1, g2, A, B, C))break;
            result.gradient = std::hypot(g1, g2); result.diff_step = d;
            result.hmin = (A + B - std::hypot(A - B, 2 * C)) / 2;
            result.hmax = (A + B + std::hypot(A - B, 2 * C)) / 2;
            if (result.gradient < 1e-5)break;
            bool accepted = false;
            for (int inner = 0; inner < 35; ++inner) {
                double a = A + alpha, b = B + alpha, det = a * b - C * C;
                if (a > 0 && det > 1e-18) {
                    Params q = p; q.t1 -= (b * g1 - C * g2) / det; q.t2 -= (-C * g1 + a * g2) / det;
                    double gn = objective(q);
                    if (std::isfinite(gn) && gn < g - 1e-10) {
                        p = q; g = gn; alpha *= C1; accepted = true; ++result.iterations;
                        if (verbose)std::cout << "  Iter " << result.iterations << " | fuel=" << g << " | grad=" << result.gradient << "\n";
                        break;
                    }
                }
                alpha *= C2;
            }
            if (!accepted)break;
        }
        alpha = .01;
    }
    double g1, g2, A, B, C;
    double final_d1 = p.t2 > 2000 ? .0001 : .01, final_d2 = p.t2 > 2000 ? .1 : .01;
    bool ok = local_derivatives(p, g, final_d1, final_d2, g1, g2, A, B, C);
    if (p.t2 > 2000 && (!ok || std::hypot(g1, g2) >= EPS_EXTR)) {
        refine_t1(p, g);
        ok = local_derivatives(p, g, final_d1, final_d2, g1, g2, A, B, C);
    }
    if (ok) { result.gradient = std::hypot(g1, g2); result.diff_step = final_d1; result.diff_step2 = final_d2; result.hmin = (A + B - std::hypot(A - B, 2 * C)) / 2; result.hmax = (A + B + std::hypot(A - B, 2 * C)) / 2; }
    if (!ok) { result.gradient = invalid_cost(); result.hmin = invalid_cost(); result.hmax = invalid_cost(); result.diff_step = final_d1; result.diff_step2 = final_d2; }
    result.converged = ok && result.gradient < EPS_EXTR && result.hmin>0;
    if (info)*info = result;
    if (verbose) std::cout << "  Final gradient=" << result.gradient << " | min Hessian eigenvalue=" << result.hmin << " | " << (result.converged ? "local minimum test passed" : "local minimum NOT confirmed") << "\n";
    return result.converged;
}
inline double diff_mass_pg_mkonstr(const Params& p, double delta_m = 1.0) {
    Params plus = p, minus = p; plus.m0 += delta_m; minus.m0 -= delta_m;
    if (!optimize(plus, nullptr, false) || !optimize(minus, nullptr, false))return invalid_cost();
    double a = plus.m0 - calcMass(plus) - (MKONSTR + delta_m), b = minus.m0 - calcMass(minus) - (MKONSTR - delta_m);
    return (a - b) / (2 * delta_m);
}
inline double diff_mass_pg_W(const Params& p, double delta_W = 1.0) {
    Params plus = p, minus = p; plus.W += delta_W; minus.W -= delta_W;
    if (!optimize(plus, nullptr, false) || !optimize(minus, nullptr, false))return invalid_cost();
    return ((plus.m0 - calcMass(plus) - MKONSTR) - (minus.m0 - calcMass(minus) - MKONSTR)) / (2 * delta_W);
}
