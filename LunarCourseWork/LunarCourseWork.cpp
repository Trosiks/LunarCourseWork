#include <iostream>
#define NOMINMAX
#include <windows.h>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include "xlsxwriter.h"
#include "math_model.h"

void write_trajectory_data(lxw_workbook* wb, lxw_worksheet* ws, const std::vector<State>& traj, const std::vector<double>& t_hist, const Params& p, const std::string& title) {
    worksheet_set_column(ws, 0, 16, 19, NULL);
    worksheet_write_string(ws, 0, 0, "t, s", NULL);
    worksheet_write_string(ws, 0, 1, "m, kg", NULL);
    worksheet_write_string(ws, 0, 2, "Vx, m/s", NULL);
    worksheet_write_string(ws, 0, 3, "Vy, m/s", NULL);
    worksheet_write_string(ws, 0, 4, "x, km", NULL);
    worksheet_write_string(ws, 0, 5, "y, km", NULL);
    worksheet_write_string(ws, 0, 6, "h, km", NULL);
    worksheet_write_string(ws, 0, 7, "V, m/s", NULL);
    worksheet_write_string(ws, 0, 8, "r, km", NULL);
    worksheet_write_string(ws, 0, 9, "vartheta, deg", NULL);
    worksheet_write_string(ws, 0, 10, "theta_c, deg", NULL);
    worksheet_write_string(ws, 0, 11, "alpha, deg", NULL);
    worksheet_write_string(ws, 0, 12, "phi, deg", NULL);
    worksheet_write_string(ws, 0, 13, "theta, deg", NULL);
    worksheet_write_string(ws, 0, 14, "Phase", NULL);
    worksheet_write_string(ws, 0, 15, "Control_loss, m/s", NULL);
    worksheet_write_string(ws, 0, 16, "Gravity_loss, m/s", NULL);

    for (size_t i = 0; i < traj.size(); ++i) {
        double r = std::sqrt(traj[i].x * traj[i].x + (RM + traj[i].y) * (RM + traj[i].y));
        double h = (r - RM) / 1000.0;
        double V = std::sqrt(traj[i].Vx * traj[i].Vx + traj[i].Vy * traj[i].Vy);

        double vartheta_rad = getTheta(t_hist[i], p);
        double theta_c_rad = V < 1e-12 ? PI / 2 : atan2(traj[i].Vy, traj[i].Vx);
        double alpha_rad = atan2(sin(vartheta_rad - theta_c_rad), cos(vartheta_rad - theta_c_rad));
        double phi_rad = atan2(traj[i].x, RM + traj[i].y);
        if (phi_rad < 0 && traj[i].x < 0) phi_rad += 2 * PI;
        double theta_rad = atan2(sin(theta_c_rad + phi_rad), cos(theta_c_rad + phi_rad));
        bool coast = t_hist[i] > p.t1 && t_hist[i] < p.t2;

        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 0, t_hist[i], NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 1, traj[i].m, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 2, traj[i].Vx, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 3, traj[i].Vy, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 4, traj[i].x / 1000.0, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 5, traj[i].y / 1000.0, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 6, h, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 7, V, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 8, r / 1000.0, NULL);
        if (!coast) worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 9, vartheta_rad * 180.0 / PI, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 10, theta_c_rad * 180.0 / PI, NULL);
        if (!coast) worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 11, alpha_rad * 180.0 / PI, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 12, phi_rad * 180.0 / PI, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 13, theta_rad * 180.0 / PI, NULL);
        worksheet_write_string(ws, static_cast<lxw_row_t>(i + 1), 14, coast ? "Coast" : t_hist[i] <= p.t1 ? "AUT1" : "AUT2", NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 15, traj[i].loss_control, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(i + 1), 16, traj[i].loss_gravity, NULL);
    }


}

void write_report_table(lxw_workbook* wb, lxw_worksheet* ws, const std::vector<State>& traj, const std::vector<double>& t_hist, const Params& p, const std::string& title) {
    worksheet_set_column(ws, 0, 16, 19, NULL);
    worksheet_write_string(ws, 0, 0, "t, s", NULL);
    worksheet_write_string(ws, 0, 1, "m, kg", NULL);
    worksheet_write_string(ws, 0, 2, "Vx, m/s", NULL);
    worksheet_write_string(ws, 0, 3, "Vy, m/s", NULL);
    worksheet_write_string(ws, 0, 4, "x, km", NULL);
    worksheet_write_string(ws, 0, 5, "y, km", NULL);
    worksheet_write_string(ws, 0, 6, "h, km", NULL);
    worksheet_write_string(ws, 0, 7, "V, m/s", NULL);
    worksheet_write_string(ws, 0, 8, "r, km", NULL);
    worksheet_write_string(ws, 0, 9, "vartheta, deg", NULL);
    worksheet_write_string(ws, 0, 10, "theta_c, deg", NULL);
    worksheet_write_string(ws, 0, 11, "alpha, deg", NULL);
    worksheet_write_string(ws, 0, 12, "phi, deg", NULL);
    worksheet_write_string(ws, 0, 13, "theta, deg", NULL);
    worksheet_write_string(ws, 0, 14, "Phase", NULL);
    worksheet_write_string(ws, 0, 15, "Control_loss, m/s", NULL);
    worksheet_write_string(ws, 0, 16, "Gravity_loss, m/s", NULL);

    auto find_idx = [&](double target) {
        size_t best = 0;
        double min_diff = 1e9;
        for (size_t i = 0; i < t_hist.size(); ++i) {
            double diff = std::abs(t_hist[i] - target);
            if (diff < min_diff) { min_diff = diff; best = i; }
        }
        return best;
        };

    std::vector<size_t> indices;
    indices.push_back(0);
    indices.push_back(find_idx(TV));
    indices.push_back(find_idx(p.t1));
    indices.push_back(find_idx(p.t2));
    indices.push_back(traj.size() - 1);
    for (double t = 50; t < t_hist.back(); t += 50) indices.push_back(find_idx(t));
    std::sort(indices.begin(), indices.end());
    indices.erase(std::unique(indices.begin(), indices.end()), indices.end());

    for (size_t k = 0; k < indices.size(); ++k) {
        size_t i = indices[k];
        double r = std::sqrt(traj[i].x * traj[i].x + (RM + traj[i].y) * (RM + traj[i].y));
        double h = (r - RM) / 1000.0;
        double V = std::sqrt(traj[i].Vx * traj[i].Vx + traj[i].Vy * traj[i].Vy);

        double vartheta_rad = getTheta(t_hist[i], p);
        double theta_c_rad = V < 1e-12 ? PI / 2 : atan2(traj[i].Vy, traj[i].Vx);
        double alpha_rad = atan2(sin(vartheta_rad - theta_c_rad), cos(vartheta_rad - theta_c_rad));
        double phi_rad = atan2(traj[i].x, RM + traj[i].y);
        if (phi_rad < 0 && traj[i].x < 0) phi_rad += 2 * PI;
        double theta_rad = atan2(sin(theta_c_rad + phi_rad), cos(theta_c_rad + phi_rad));
        bool coast = t_hist[i] > p.t1 && t_hist[i] < p.t2;

        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 0, t_hist[i], NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 1, traj[i].m, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 2, traj[i].Vx, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 3, traj[i].Vy, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 4, traj[i].x / 1000.0, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 5, traj[i].y / 1000.0, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 6, h, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 7, V, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 8, r / 1000.0, NULL);
        if (!coast) worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 9, vartheta_rad * 180.0 / PI, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 10, theta_c_rad * 180.0 / PI, NULL);
        if (!coast) worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 11, alpha_rad * 180.0 / PI, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 12, phi_rad * 180.0 / PI, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 13, theta_rad * 180.0 / PI, NULL);
        worksheet_write_string(ws, static_cast<lxw_row_t>(k + 1), 14, coast ? "Coast" : t_hist[i] <= p.t1 ? "AUT1" : "AUT2", NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 15, traj[i].loss_control, NULL);
        worksheet_write_number(ws, static_cast<lxw_row_t>(k + 1), 16, traj[i].loss_gravity, NULL);
    }
}

void write_checked(lxw_worksheet* ws, lxw_row_t row, lxw_col_t col, double value) {
    if (std::isfinite(value)) worksheet_write_number(ws, row, col, value, NULL);
    else worksheet_write_string(ws, row, col, "No converged solution", NULL);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::cout << std::setprecision(12);

    std::string excel_filename = "Result_72_17.xlsx";    // файл
    std::string target_group = "72";    // группа
    int target_variant = 17;     // вариант

    double W_ist = 0, P1 = 0, P2 = 0, h11 = 0, h12 = 0, h21 = 0, h22 = 0;
    bool found = false;

    std::ifstream file("variants.txt");
    if (!file.is_open()) {
        std::cout << "Error: Cannot open variants.txt." << std::endl;
        return 1;
    }

    std::string line;
    std::string current_group = "";

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line = line.substr(3);

        size_t start = line.find("[");
        size_t end = line.find("]");
        if (start != std::string::npos && end != std::string::npos) {
            current_group = line.substr(start + 1, end - start - 1);
            continue;
        }

        if (current_group == target_group) {
            std::stringstream ss(line);
            int var;
            if (ss >> var && var == target_variant) {
                if (ss >> W_ist >> P1 >> P2 >> h11 >> h12 >> h21 >> h22) {
                    P1 *= 1000.0;
                    P2 *= 1000.0;
                    h11 *= 1000.0;
                    h12 *= 1000.0;
                    h21 *= 1000.0;
                    h22 *= 1000.0;
                    found = true;
                    break;
                }
            }
        }
    }
    file.close();

    if (!found) {
        std::cout << "Error: Variant " << target_variant << " for group " << target_group << " not found." << std::endl;
        return 1;
    }

    double theta_dot1_init = -0.003;
    double theta_2_init = -0.1;

    double t1_arr[4] = { 300.0, 300.0, 300.0, 300.0 };
    double t2_arr[4] = { 800.0, 800.0, 800.0, 800.0 };

    lxw_workbook* workbook = workbook_new(excel_filename.c_str());
    if (!workbook) { std::cerr << "Cannot create workbook\n"; return 1; }
    lxw_worksheet* ws_res = workbook_add_worksheet(workbook, "Results");
    lxw_worksheet* ws_deriv = workbook_add_worksheet(workbook, "Derivatives");
    lxw_worksheet* ws_orb = workbook_add_worksheet(workbook, "Intermediate_Orbits");
    lxw_worksheet* ws_loss = workbook_add_worksheet(workbook, "Velocity_Losses");
    if (!ws_res || !ws_deriv || !ws_orb || !ws_loss) { std::cerr << "Cannot create workbook\n"; workbook_close(workbook); return 1; }
    const char* loss_headers[] = { "Case","Segment","t_start, s","t_end, s","Ideal_dV, m/s","Control_loss, m/s","Gravity_loss, m/s","Actual_dV, m/s","Balance_error, m/s" };
    for (int j = 0; j < 9; ++j) worksheet_write_string(ws_loss, 0, j, loss_headers[j], NULL);


    worksheet_set_column(ws_res, 0, 0, 37, NULL);
    worksheet_set_column(ws_res, 1, 4, 22, NULL);
    worksheet_set_column(ws_deriv, 0, 0, 34, NULL);
    worksheet_set_column(ws_deriv, 1, 3, 23, NULL);
    worksheet_set_column(ws_orb, 0, 4, 18, NULL);
    worksheet_set_column(ws_loss, 0, 8, 22, NULL);
    worksheet_write_string(ws_res, 0, 0, "Param", NULL);
    worksheet_write_string(ws_res, 0, 1, "h11", NULL);
    worksheet_write_string(ws_res, 0, 2, "h12", NULL);
    worksheet_write_string(ws_res, 0, 3, "h21", NULL);
    worksheet_write_string(ws_res, 0, 4, "h22", NULL);

    worksheet_write_string(ws_res, 1, 0, "t1", NULL);
    worksheet_write_string(ws_res, 2, 0, "t2", NULL);
    worksheet_write_string(ws_res, 3, 0, "t_k, s", NULL);
    worksheet_write_string(ws_res, 4, 0, "t_coast, s", NULL);
    worksheet_write_string(ws_res, 5, 0, "theta_dot1", NULL);
    worksheet_write_string(ws_res, 6, 0, "theta_2", NULL);
    worksheet_write_string(ws_res, 7, 0, "Fuel_cost", NULL);

    worksheet_write_string(ws_res, 8, 0, "V_ideal (m/s)", NULL);
    worksheet_write_string(ws_res, 9, 0, "V_k (m/s)", NULL);
    worksheet_write_string(ws_res, 10, 0, "dV_loss (m/s)", NULL);
    const char* diagnostics[] = { "m_k, kg","m_payload, kg","dr, m","dV, m/s","theta, deg","Gradient norm","Hessian lambda_min","Hessian lambda_max","FD step t1, s","BVP status","Local minimum test","Fuel limit status","P, N","Target h, km","W, m/s","Mass balance error, kg","dt/2 dr, m","dt/2 dV, m/s","dt/2 theta, deg","dt/2 fuel difference, kg","FD step t2, s","Gradient tolerance test","Min coast altitude, km","Coast mass drift, kg","Coast specific energy drift, m2/s2" };
    for (int j = 0; j < 25; ++j)worksheet_write_string(ws_res, 11 + j, 0, diagnostics[j], NULL);

    worksheet_write_string(ws_orb, 0, 0, "Param", NULL);
    worksheet_write_string(ws_orb, 0, 1, "h11", NULL);
    worksheet_write_string(ws_orb, 0, 2, "h12", NULL);
    worksheet_write_string(ws_orb, 0, 3, "h21", NULL);
    worksheet_write_string(ws_orb, 0, 4, "h22", NULL);
    worksheet_write_string(ws_orb, 1, 0, "a (km)", NULL);
    worksheet_write_string(ws_orb, 2, 0, "e", NULL);
    worksheet_write_string(ws_orb, 3, 0, "r_a (km)", NULL);
    worksheet_write_string(ws_orb, 4, 0, "r_p (km)", NULL);
    worksheet_write_string(ws_orb, 5, 0, "p (km)", NULL);
    worksheet_write_string(ws_orb, 6, 0, "b (km)", NULL);
    worksheet_write_string(ws_orb, 7, 0, "h_a (km)", NULL);
    worksheet_write_string(ws_orb, 8, 0, "h_p (km)", NULL);

    std::vector<Params> params(4);
    double h_arr[4] = { h11, h12, h21, h22 };
    double P1_arr[4] = { P1, P1, P2, P2 };
    double P2_arr[4] = { P1, P1, P2, P2 };

    for (int i = 0; i < 4; ++i) {
        params[i].W = W_ist;
        params[i].P1 = P1_arr[i];
        params[i].P2 = P2_arr[i];
        params[i].h = h_arr[i];
        params[i].t1 = t1_arr[i];
        params[i].t2 = t2_arr[i];
        params[i].theta_dot1 = theta_dot1_init;
        params[i].theta_2 = theta_2_init;
        params[i].m0 = 3000.0;
    }

    if (target_group == "72" && target_variant == 17) {
        double a[] = { 350,390,530,560 }, b[] = { 570,740,970,1330 };
        double k[] = { -.0051,-.0047,-.0036,-.0034 }, q[] = { -.21,-.31,-.42,-.77 };
        for (int i = 0; i < 4; ++i) { params[i].t1 = a[i]; params[i].t2 = b[i]; params[i].theta_dot1 = k[i]; params[i].theta_2 = q[i]; }
    }
    bool all_ok = true;
    for (int i = 0; i < 4; ++i) {
        std::cout << "Optimizing variant " << i + 1 << " of 4..." << std::endl;

        if (!find_initial_guess(params[i])) { std::cerr << "BVP start failed for case " << i + 1 << "\n"; workbook_close(workbook); return 2; }
        OptInfo info;
        bool opt_ok = optimize(params[i], &info);
        State terminal = { 0,0,0,0,params[i].m0 }; double tk;
        double fuel = integrate(params[i], terminal, tk);
        double dr, dtheta; residuals(terminal, params[i].h, dr, dtheta);
        double dv = speed(terminal) - std::sqrt(MU / (RM + params[i].h));
        bool bvp_ok = std::isfinite(fuel) && std::abs(dr) < 1e-3 && std::abs(dtheta) * 180 / PI < 1e-5 && std::abs(dv) < EPS_V;
        if (!bvp_ok) { std::cerr << "BVP failed for case " << i + 1 << "\n"; workbook_close(workbook); return 2; }
        all_ok = all_ok && opt_ok && fuel <= 1525;
        worksheet_write_number(ws_res, 3, i + 1, tk, NULL);
        worksheet_write_number(ws_res, 4, i + 1, params[i].t2 - params[i].t1, NULL);
        double checks[] = { terminal.m,terminal.m - MKONSTR,dr,dv,dtheta * 180 / PI,info.gradient,info.hmin,info.hmax,info.diff_step };
        for (int j = 0; j < 9; ++j)write_checked(ws_res, 11 + j, i + 1, checks[j]);
        worksheet_write_string(ws_res, 20, i + 1, "PASS", NULL);
        worksheet_write_string(ws_res, 21, i + 1, opt_ok ? "PASS (local)" : "NOT CONFIRMED", NULL);
        worksheet_write_string(ws_res, 22, i + 1, fuel <= 1525 ? "PASS" : "EXCEEDS 1525 kg", NULL);
        worksheet_write_number(ws_res, 23, i + 1, params[i].P1, NULL);
        worksheet_write_number(ws_res, 24, i + 1, params[i].h / 1000, NULL);
        worksheet_write_number(ws_res, 25, i + 1, params[i].W, NULL);
        double exact = params[i].P1 / params[i].W * params[i].t1 + params[i].P2 / params[i].W * (tk - params[i].t2);
        worksheet_write_number(ws_res, 26, i + 1, fuel - exact, NULL);
        State half = { 0,0,0,0,params[i].m0 }; double th; double fh = integrate(params[i], half, th, nullptr, nullptr, DT / 2);
        double rh, ah; residuals(half, params[i].h, rh, ah);
        if (std::isfinite(fh)) { worksheet_write_number(ws_res, 27, i + 1, rh, NULL); worksheet_write_number(ws_res, 28, i + 1, speed(half) - std::sqrt(MU / (RM + params[i].h)), NULL); worksheet_write_number(ws_res, 29, i + 1, ah * 180 / PI, NULL); worksheet_write_number(ws_res, 30, i + 1, fh - fuel, NULL); }
        write_checked(ws_res, 31, i + 1, info.diff_step2);
        worksheet_write_string(ws_res, 32, i + 1, std::isfinite(info.gradient) && info.gradient < EPS_EXTR ? "PASS" : "NOT CONFIRMED", NULL);
        std::cout << "  Boundary errors: " << dr << " m; " << dv << " m/s; " << dtheta * 180 / PI << " deg\n";

        double cost = calcMass(params[i]);
        double m_k = params[i].m0 - cost;

        double V_ideal = params[i].W * std::log(params[i].m0 / m_k);
        double V_k = std::sqrt(MU / (RM + params[i].h));
        double dV_loss = V_ideal - V_k;

        worksheet_write_number(ws_res, 1, i + 1, params[i].t1, NULL);
        worksheet_write_number(ws_res, 2, i + 1, params[i].t2, NULL);
        worksheet_write_number(ws_res, 5, i + 1, params[i].theta_dot1, NULL);
        worksheet_write_number(ws_res, 6, i + 1, params[i].theta_2, NULL);
        worksheet_write_number(ws_res, 7, i + 1, cost, NULL);

        worksheet_write_number(ws_res, 8, i + 1, V_ideal, NULL);
        worksheet_write_number(ws_res, 9, i + 1, V_k, NULL);
        worksheet_write_number(ws_res, 10, i + 1, dV_loss, NULL);
    }

    std::cout << "Calculating derivatives..." << std::endl;
    worksheet_write_string(ws_deriv, 0, 0, "Param", NULL);
    worksheet_write_string(ws_deriv, 0, 1, "h21 (P1)", NULL);
    worksheet_write_string(ws_deriv, 0, 2, "h21 (P2)", NULL);
    worksheet_write_string(ws_deriv, 0, 3, "Perturbation", NULL);
    Params dparams[2] = { params[1],params[2] };
    if (dparams[0].h != h21) { dparams[0].h = h21; if (!find_initial_guess(dparams[0]) || !optimize(dparams[0])) { std::cerr << "Derivative base failed\n"; workbook_close(workbook); return 2; } }
    const double deltas[] = { 1,5,10 };
    for (int j = 0; j < 3; ++j) {
        int row = 1 + 2 * j;
        worksheet_write_string(ws_deriv, row, 0, "d_mpg_d_mkonstr (kg/kg)", NULL);
        worksheet_write_string(ws_deriv, row + 1, 0, "d_mpg_d_W (kg/(m/s))", NULL);
        worksheet_write_number(ws_deriv, row, 3, deltas[j], NULL);
        worksheet_write_number(ws_deriv, row + 1, 3, deltas[j], NULL);
        for (int i = 0; i < 2; ++i) { double dm = diff_mass_pg_mkonstr(dparams[i], deltas[j]), dw = diff_mass_pg_W(dparams[i], deltas[j]); write_checked(ws_deriv, row, i + 1, dm); write_checked(ws_deriv, row + 1, i + 1, dw); all_ok = all_ok && std::isfinite(dm) && std::isfinite(dw); }
    }

    std::string names[4] = { "Traj_h11", "Traj_h12", "Traj_h21", "Traj_h22" };
    std::string report_names[4] = { "Report_h11", "Report_h12", "Report_h21", "Report_h22" };

    for (int i = 0; i < 4; ++i) {
        State s = { 0, 0, 0, 0, params[i].m0 };
        double t_end;
        std::vector<State> traj;
        std::vector<double> time_history;
        if (!std::isfinite(integrate(params[i], s, t_end, &traj, &time_history)) || traj.empty()) { std::cerr << "Trajectory export failed\n"; workbook_close(workbook); return 2; }

        int idx_t1 = 0;
        double min_diff = 1e9;
        for (size_t k = 0; k < time_history.size(); ++k) {
            if (std::abs(time_history[k] - params[i].t1) < min_diff) {
                min_diff = std::abs(time_history[k] - params[i].t1);
                idx_t1 = k;
            }
        }

        double x1 = traj[idx_t1].x;
        double y1 = traj[idx_t1].y;
        double Vx1 = traj[idx_t1].Vx;
        double Vy1 = traj[idx_t1].Vy;

        double r1 = std::sqrt(x1 * x1 + (RM + y1) * (RM + y1));
        double V1 = std::sqrt(Vx1 * Vx1 + Vy1 * Vy1);
        double h_mom = x1 * Vy1 - (RM + y1) * Vx1;
        double energy = V1 * V1 / 2.0 - MU / r1;

        double a = -MU / (2.0 * energy);
        double e2 = 1.0 - (h_mom * h_mom) / (MU * a);
        if (energy >= 0 || e2 < -1e-10 || e2 >= 1) { std::cerr << "Intermediate orbit is not a valid ellipse\n"; workbook_close(workbook); return 2; }
        double e = std::sqrt((std::max)(0.0, e2));
        double r_a = a * (1.0 + e);
        double r_p = a * (1.0 - e);

        worksheet_write_number(ws_orb, 1, i + 1, a / 1000.0, NULL);
        worksheet_write_number(ws_orb, 2, i + 1, e, NULL);
        worksheet_write_number(ws_orb, 3, i + 1, r_a / 1000.0, NULL);
        worksheet_write_number(ws_orb, 4, i + 1, r_p / 1000.0, NULL);
        worksheet_write_number(ws_orb, 5, i + 1, h_mom * h_mom / MU / 1000, NULL);
        worksheet_write_number(ws_orb, 6, i + 1, a * std::sqrt(1 - e * e) / 1000, NULL);
        worksheet_write_number(ws_orb, 7, i + 1, (r_a - RM) / 1000, NULL);
        worksheet_write_number(ws_orb, 8, i + 1, (r_p - RM) / 1000, NULL);
        size_t idx2 = 0;
        for (size_t j = 0; j < time_history.size(); ++j)if (std::abs(time_history[j] - params[i].t2) < std::abs(time_history[idx2] - params[i].t2))idx2 = j;
        double min_coast = radius(traj[idx_t1]) - RM, max_mass_drift = 0, max_energy_drift = 0;
        for (size_t j = static_cast<size_t>(idx_t1); j <= idx2; ++j) {
            min_coast = (std::min)(min_coast, radius(traj[j]) - RM);
            max_mass_drift = (std::max)(max_mass_drift, std::abs(traj[j].m - traj[idx_t1].m));
            double en = speed(traj[j]) * speed(traj[j]) / 2 - MU / radius(traj[j]);
            max_energy_drift = (std::max)(max_energy_drift, std::abs(en - energy));
        }
        worksheet_write_number(ws_res, 33, i + 1, min_coast / 1000, NULL);
        worksheet_write_number(ws_res, 34, i + 1, max_mass_drift, NULL);
        worksheet_write_number(ws_res, 35, i + 1, max_energy_drift, NULL);
        size_t indices[] = { 0,static_cast<size_t>(idx_t1),idx2,traj.size() - 1 };
        const char* segments[] = { "AUT1","Coast","AUT2","Total" };
        for (int j = 0; j < 4; ++j) {
            size_t l = j == 3 ? 0 : indices[j], r = j == 3 ? indices[3] : indices[j + 1];
            double ideal = params[i].W * std::log(traj[l].m / traj[r].m), u = traj[r].loss_control - traj[l].loss_control, gr = traj[r].loss_gravity - traj[l].loss_gravity, actual = speed(traj[r]) - speed(traj[l]);
            int row = 1 + 4 * i + j;
            worksheet_write_string(ws_loss, row, 0, names[i].c_str(), NULL);
            worksheet_write_string(ws_loss, row, 1, segments[j], NULL);
            double vals[] = { time_history[l],time_history[r],ideal,u,gr,actual,ideal - u - gr - actual };
            for (int col = 0; col < 7; ++col)worksheet_write_number(ws_loss, row, col + 2, vals[col], NULL);
        }
        std::string fuel_name = "Fuel_" + names[i].substr(5);
        lxw_worksheet* ws_fuel = workbook_add_worksheet(workbook, fuel_name.c_str());
        if (!ws_fuel) { workbook_close(workbook); return 3; }
        worksheet_write_string(ws_fuel, 0, 0, "t1, s", NULL); worksheet_write_string(ws_fuel, 0, 1, "Fuel(t1), kg", NULL);
        worksheet_write_string(ws_fuel, 0, 2, "t2, s", NULL); worksheet_write_string(ws_fuel, 0, 3, "Fuel(t2), kg", NULL);
        for (int j = -15; j <= 15; ++j) {
            int row = j + 16; double d1 = j * (params[i].t2 > 2000 ? .00025 : 2.0), d2 = j * (params[i].t2 > 2000 ? .5 : 2.0);
            worksheet_write_number(ws_fuel, row, 0, params[i].t1 + d1, NULL); write_checked(ws_fuel, row, 1, offset_cost(params[i], d1, 0));
            worksheet_write_number(ws_fuel, row, 2, params[i].t2 + d2, NULL); write_checked(ws_fuel, row, 3, offset_cost(params[i], 0, d2));
        }

        lxw_worksheet* ws_data = workbook_add_worksheet(workbook, names[i].c_str());
        if (!ws_data) { workbook_close(workbook); return 3; }
        write_trajectory_data(workbook, ws_data, traj, time_history, params[i], names[i]);

        lxw_worksheet* ws_report = workbook_add_worksheet(workbook, report_names[i].c_str());
        if (!ws_report) { workbook_close(workbook); return 3; }
        write_report_table(workbook, ws_report, traj, time_history, params[i], report_names[i]);
    }

    lxw_error err = workbook_close(workbook);
    if (err != LXW_NO_ERROR) { std::cerr << "XLSX write error: " << static_cast<int>(err) << " (close the Excel file before rerunning)\n"; return 3; }
    std::cout << "File created: " << excel_filename << std::endl;
    if (!all_ok) std::cout << "WARNING: inspect Results status rows; not every optimization is confirmed.\n";
    return all_ok ? 0 : 4;
}