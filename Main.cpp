#include <bits/stdc++.h>
#include <windows.h>
#include "Algorithms/Common.h"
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

// ---------------- Choose the data set (uncomment exactly one) ----------------

//const string DATA_SET = "Sparse_Data";
//const string DATA_SET = "Dense_Data";
const string DATA_SET = "General_Data";
//const string DATA_SET = "Yline_Data";
//const string DATA_SET = "Xline_Data";

// Time limit in ms, an algorithm that needs more is stopped and printed as "inf"
const double TIME_LIMIT = 10000.0;
const double INF = numeric_limits<double>::infinity();

// An algorithm: number used in runAlgorithm, name in the tables, folder of the visualization
struct Algo {
    int id;
    string name;
    string folder;
};

// ---------------- Choose the algorithms (comment out the ones you do not want) ----------------

vector<Algo> algos = {
    //{0, "Basic Approach",     "output_basic_approach"},
    //{1, "Basic Separators",   "output_basic"},
    //{2, "Median Separators",  "output_median"},
    //{3, "Degree Approach",    "output_degree"},
    //{4, "Degree Separators",  "output_degree_sep"},
    //{5, "Degree Separators 2","output_degree_sep_2"},
    //{8, "Zero Degree Sep.",   "output_zero_degree"},
    {6, "Clique Median Sep.", "output_clique_median"},
    {7, "Cir-Cliq-Med Sep.",  "output_circle_clique_median"},
    {9, "Grid-Cliq-Med Sep.", "output_grid_clique_median"},
};

string timeStr(double t) {
    if (t > TIME_LIMIT) return "inf";
    ostringstream out;
    out << t;
    return out.str();
}

// Reads input_t, returns false if the file does not exist
bool readInput(int t, int& n, int& r, vector<pair<int, int>>& points) {
    string name = "Data/" + DATA_SET + "/input_" + to_string(t) + ".txt";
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
    out << time << " " << result.size() << " " << Common::recursiveCalls << endl;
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
double runLimited(int algo, int t, vector<pair<int, int>>& result, long long& calls) {
    result.clear();
    calls = 0;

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
    fin >> time >> k >> calls;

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

    int m = algos.size();

    // Data for the final summary
    vector<int> fastestCount(m, 0);     // on how many data sets the algorithm was the fastest
    vector<double> totalTime(m, 0.0);   // sum of the times, becomes inf if one run was inf
    vector<double> totalCalls(m, 0.0);  // sum of the calls, becomes inf if one run was inf
    int numSets = 0;                    // number of data sets that were processed

    cout << "Data set: " << DATA_SET << endl;

    // Go through all data sets: input_1, input_2, ..., input_k
    for (int t = 1; ; t++) {
        int n, r;
        vector<pair<int, int>> points;

        // No more data sets
        if (!readInput(t, n, r, points)) {
            if (t == 1) {
                cerr << "Error: could not open Data/" << DATA_SET << "/input_1.txt" << endl;
                return 1;
            }
            break;
        }

        SvgWriter writer;

        // File name of the visualization of this data set: output_1.svg, output_2.svg, ...
        string file = "/output_" + to_string(t) + ".svg";

               vector<vector<pair<int, int>>> results(m);
        vector<double> times(m, INF);
        vector<long long> calls(m, 0);

        // ---------------- Run all chosen algorithms ----------------
        for (int i = 0; i < m; i++) {
            times[i] = runLimited(algos[i].id, t, results[i], calls[i]);

            if (times[i] <= TIME_LIMIT) {
                writer.write(points, results[i], "Visualization/output/" + algos[i].folder + file, r);
            }
        }

        // ---------------- Update the summary data ----------------
        numSets++;

        double best = INF;
        for (int i = 0; i < m; i++) {
            best = min(best, times[i]);
            totalTime[i] += times[i];

            if (times[i] > TIME_LIMIT) totalCalls[i] += INF;
            else totalCalls[i] += calls[i];
        }

        // Everybody that is as fast as the best one counts as fastest (nobody if all are inf)
        if (best <= TIME_LIMIT) {
            for (int i = 0; i < m; i++) {
                if (times[i] == best) fastestCount[i]++;
            }
        }

        cout << endl << "==================== input_" << t << " ====================" << endl;
        cout << "n = " << n << endl;

        // ---------------- Time Comparison ----------------
        cout << endl << "==== Time Comparison ====" << endl;
        cout << left << setw(22) << "Algorithm"
             << setw(12) << "Set size"
             << setw(14) << "Time (ms)"
             << "Rec. calls" << endl;
        cout << string(60, '-') << endl;

        for (int i = 0; i < m; i++) {
            cout << left << setw(22) << algos[i].name
                 << setw(12) << results[i].size()
                 << setw(14) << timeStr(times[i])
                 << (times[i] > TIME_LIMIT ? "inf" : to_string(calls[i])) << endl;
        }
    }

    // ---------------- Summary over all data sets ----------------
    cout << endl << "==================== Summary ====================" << endl;
    cout << "Data set: " << DATA_SET << ", number of inputs: " << numSets << endl;
    cout << endl;
        cout << left << setw(22) << "Algorithm"
         << setw(12) << "Fastest"
         << setw(16) << "Avg time (ms)"
         << "Avg rec. calls" << endl;
    cout << string(66, '-') << endl;

    for (int i = 0; i < m; i++) {
        double avg = totalTime[i] / numSets;

        cout << left << setw(22) << algos[i].name
             << setw(12) << (to_string(fastestCount[i]) + "/" + to_string(numSets))
             << setw(16) << timeStr(avg)
             << (totalCalls[i] == INF ? "inf" : to_string((long long)(totalCalls[i] / numSets))) << endl;
    }

    return 0;
}