#include <bits/stdc++.h>
#include <windows.h>
#include "Algorithms/Basic_Approach.h"
#include "Algorithms/Median_Separators.h"
#include "Visualization/SvgWriter.h"
#include "Algorithms/Basic_Separators.h"
#include "Algorithms/Degree_Approach.h"
#include "Algorithms/Degree_Separators.h"
#include "Algorithms/Clique_Median_Separator.h"
#include "Algorithms/Degree_Separators_2.h"
#include "Algorithms/Circle_Clique_Median_Separators.h"
#include "Algorithms/Zero_Degree_Separators.h"
#include "Algorithms/Grid_Clique_Median_Separators.h"

using namespace std;
using namespace std::chrono;

// Time limit in ms, an algorithm that needs more is stopped and printed as "inf"
const double TIME_LIMIT = 10000.0;
const double INF = numeric_limits<double>::infinity();

string timeStr(double t) {
    if (t > TIME_LIMIT) return "inf";
    ostringstream out;
    out << t;
    return out.str();
}

// Reads input_t, returns false if the file does not exist
bool readInput(int t, int& n, int& r, vector<pair<int, int>>& points) {
    string name = "Data/input_" + to_string(t) + ".txt";
    ifstream fin(name);

    if (!fin.is_open()) return false;

    fin >> n >> r;

    points.assign(n, {0, 0});

    for (int i = 0; i < n; i++) {
        fin >> points[i].first >> points[i].second;
    }

    fin.close();

    // Remove duplicate points
    sort(points.begin(), points.end());
    points.erase(unique(points.begin(), points.end()), points.end());

    return true;
}

// Runs the algorithm with the given number
vector<pair<int, int>> runAlgorithm(int algo, const vector<pair<int, int>>& points, int r) {
    switch (algo) {
        case 0: { Basic_Approach a;                   return a.solve(points, r); }
        case 1: { Basic_Separators a;                 return a.solve(points, r); }
        case 2: { Median_Separators a;                return a.solve(points, r); }
        case 3: { Degree_Approach a;                  return a.solve(points, r); }
        case 4: { Degree_Separators a;                return a.solve(points, r); }
        case 5: { Degree_Separators_2 a;              return a.solve(points, r); }
        case 6: { Clique_Median_Separator a;          return a.solve(points, r); }
        case 7: { Circle_Clique_Median_Separator a;   return a.solve(points, r); }
        case 8: { Zero_Degree_Separators a;           return a.solve(points, r); }
        case 9: { Grid_Clique_Median_Separator a;     return a.solve(points, r); }
    }
    return {};
}

// Child process: solve one algorithm on one data set and write time + result into a file
int childMain(int algo, int t, const string& outFile) {
    int n, r;
    vector<pair<int, int>> points;

    if (!readInput(t, n, r, points)) return 1;

    auto start = high_resolution_clock::now();
    vector<pair<int, int>> result = runAlgorithm(algo, points, r);
    auto end = high_resolution_clock::now();

    double time = duration<double, milli>(end - start).count();

    ofstream out(outFile);
    out << time << " " << result.size() << endl;
    for (int i = 0; i < result.size(); i++) {
        out << result[i].first << " " << result[i].second << endl;
    }
    out.close();

    return 0;
}

// Runs the algorithm in a separate process (this exe started again with --child),
// so that it can really be stopped after TIME_LIMIT.
// Returns the time in ms and fills result.
// If the limit is exceeded the process is killed, the result stays empty and INF is returned.
double runLimited(int algo, int t, vector<pair<int, int>>& result) {
    result.clear();

    char exe[MAX_PATH];
    GetModuleFileNameA(NULL, exe, MAX_PATH);

    string outFile = "tmp_result_" + to_string(algo) + ".txt";
    remove(outFile.c_str());

    string cmd = "\"" + string(exe) + "\" --child " + to_string(algo) + " "
               + to_string(t) + " " + outFile;
    vector<char> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back('\0');

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);

    if (!CreateProcessA(NULL, cmdBuf.data(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        cerr << "Error: could not start child process" << endl;
        return INF;
    }

    // a little slack for starting the process and reading the input
    DWORD wait = WaitForSingleObject(pi.hProcess, (DWORD)(TIME_LIMIT + 500));

    if (wait == WAIT_TIMEOUT) {
        TerminateProcess(pi.hProcess, 1);
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        remove(outFile.c_str());
        return INF;
    }

    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    if (code != 0) {
        remove(outFile.c_str());
        return INF;
    }

    ifstream fin(outFile);
    double time;
    int k;
    fin >> time >> k;

    result.resize(k);
    for (int i = 0; i < k; i++) {
        fin >> result[i].first >> result[i].second;
    }

    fin.close();
    remove(outFile.c_str());

    // the solve itself was too slow
    if (time > TIME_LIMIT) {
        result.clear();
        return INF;
    }

    return time;
}

int main(int argc, char* argv[]) {

    // Started as a child process by runLimited
    if (argc == 5 && string(argv[1]) == "--child") {
        return childMain(stoi(argv[2]), stoi(argv[3]), argv[4]);
    }


    // Go through all data sets: input_1, input_2, ..., input_m
    for (int t = 0; ; t++) {
        int n, r;
        vector<pair<int, int>> points;

        // No more data sets
        if (!readInput(t, n, r, points)) {
            if (t == 1) {
                cerr << "Error: could not open Data/input_1.txt" << endl;
                return 1;
            }
            break;
        }

        SvgWriter writer;

        // File name of the visualization of this data set: output_1.svg, output_2.svg, ...
        string file = "/output_" + to_string(t) + ".svg";

        // ---------------- Basic Approach ----------------

        vector<pair<int, int>> result1;
        double time1 = runLimited(0, t, result1);

        if (time1 <= TIME_LIMIT) {
            writer.write(points, result1, "Visualization/output/output_basic_approach" + file, r);
        }

        // ---------------- Basic Separators ----------------

        vector<pair<int, int>> result3;
        double time3 = runLimited(1, t, result3);


        if (time3 <= TIME_LIMIT) {
            writer.write(points, result3, "Visualization/output/output_basic" + file, r);
        }

        // ---------------- Median Separators ----------------

        vector<pair<int, int>> result2;
        double time2 = runLimited(2, t, result2);


        if (time2 <= TIME_LIMIT) {
            writer.write(points, result2, "Visualization/output/output_median" + file, r);
        }

        // ---------------- Degree Approach ----------------

        vector<pair<int, int>> result4;
        double time4 = runLimited(3, t, result4);


        if (time4 <= TIME_LIMIT) {
            writer.write(points, result4, "Visualization/output/output_degree" + file, r);
        }

        // ---------------- Degree Separators ----------------

        vector<pair<int, int>> result5;
        double time5 = runLimited(4, t, result5);


        if (time5 <= TIME_LIMIT) {
            writer.write(points, result5, "Visualization/output/output_degree_sep" + file, r);
        }

         // ---------------- Degree Separators 2 ---------------

        vector<pair<int, int>> result6;
        double time6 = runLimited(5, t, result6);


        if (time6 <= TIME_LIMIT) {
            writer.write(points, result6, "Visualization/output/output_degree_sep_2" + file, r);
        }

        // ---------------- Clique Median Separators ----------------

        vector<pair<int, int>> result7;
        double time7 = runLimited(6, t, result7);


        if (time7 <= TIME_LIMIT) {
            writer.write(points, result7, "Visualization/output/output_clique_median" + file, r);
        }

         // ---------------- Circle Clique Median Separators ----------------

        vector<pair<int, int>> result8;
        double time8 = runLimited(7, t, result8);


        if (time8 <= TIME_LIMIT) {
            writer.write(points, result8, "Visualization/output/output_circle_clique_median" + file, r);
        }

     // -----------------Zero Degree Separators-----------------

        vector<pair<int, int>> result9;
        double time9 = runLimited(8, t, result9);


        if (time9 <= TIME_LIMIT) {
            writer.write(points, result9, "Visualization/output/output_zero_degree" + file, r);
        }

        // -----------------Grid Clique Median Separators-----------------
        vector<pair<int, int>> result10;
        double time10 = runLimited(9, t, result10);


        if (time10 <= TIME_LIMIT) {
            writer.write(points, result10, "Visualization/output/output_grid_clique_median" + file, r);
        }

        cout << endl << "==================== input_" << t << " ====================" << endl;
        cout << "n = " << n << endl;

        // ---------------- Time Comparison ----------------
        cout << endl << "==== Time Comparison ====" << endl;
        cout << left << setw(22) << "Algorithm"
             << setw(12) << "Set size"
             << "Time (ms)" << endl;
        cout << string(46, '-') << endl;

        cout << left << setw(22) << "Basic Approach"
             << setw(12) << result1.size()
             << timeStr(time1) << endl;

        cout << left << setw(22) << "Basic Separators"
             << setw(12) << result3.size()
             << timeStr(time3) << endl;

        cout << left << setw(22) << "Median Separators"
             << setw(12) << result2.size()
             << timeStr(time2) << endl;

        cout << left << setw(22) << "Degree Approach"
             << setw(12) << result4.size()
             << timeStr(time4) << endl;

        cout << left << setw(22) << "Degree Separators"
             << setw(12) << result5.size()
             << timeStr(time5) << endl;

         cout << left << setw(22) << "Degree Separators 2"
             << setw(12) << result6.size()
             << timeStr(time6) << endl;

        cout << left << setw(22) << "Clique Median Sep."
             << setw(12) << result7.size()
             << timeStr(time7) << endl;

         cout << left << setw(22) << "Cir-Cliq-Med Sep."
             << setw(12) << result8.size()
             << timeStr(time8) << endl;

        cout << left << setw(22) << "Zero Degree Sep."
             << setw(12) << result9.size()
             << timeStr(time9) << endl;

        cout << left << setw(22) << "Grid-Cliq-Med Sep."
             << setw(12) << result10.size()
             << timeStr(time10) << endl;
    }

    return 0;
}