#include <bits/stdc++.h>
#include <windows.h>
#include "Algorithms/Common.h"
#include "Algorithms/Solver.h"
#include "Algorithms/Separators/Separators.h"
#include "Algorithms/Cliques/Cliques.h"
#include "Visualization/SvgWriter.h"

using namespace std;
using namespace std::chrono;

// ---------------- Choose the data set (uncomment exactly one) ----------------

const string DATA_SET = "Sparse_Data";
//const string DATA_SET = "Dense_Data";
//const string DATA_SET = "General_Data";
//const string DATA_SET = "Yline_Data";
//const string DATA_SET = "Xline_Data";

// Time limit in ms, an algorithm that needs more is stopped and printed as "inf"
const double TIME_LIMIT = 10000.0;
const double INF = numeric_limits<double>::infinity();

// ---------------- Choose the separators and the clique methods ----------------
// Every separator is combined with every clique method.
// Comment out the entries you do not want.

struct SepEntry {
    string name;
    SeparatorFn fn;
    bool vertical;          
};

struct CliqueEntry {
    string name;
    CliqueFn fn;
    bool needsVertical;     
};

vector<SepEntry> seps = {
    {"Median", Separators::Median, true},
    //{"Basic",  Separators::Basic,  true},
    //{"Lowest_Degree", Separators::Lowest_Degree, false},
    //{"Highest_Degree", Separators::Highest_Degree, false},
    //{"XY",      Separators::XYSplit,      true},
    //{"Smaller", Separators::SmallerSplit, true},
};

vector<CliqueEntry> cliqueMethods = {
    //{"Single", Cliques::Singletons, false},
    {"Greedy", Cliques::Greedy,     false},
   // {"Circle", Cliques::Circles,    true},
    //{"Grid",   Cliques::Grid,       true},
    {"Boxy",   Cliques::Boxy,       true},
};


struct Algo {
    int sep;
    int clique;
    string name;
    string folder;
};

vector<Algo> algos;

string lower(string s) {
    for (int i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
    return s;
}

void buildAlgos() {
    for (int i = 0; i < seps.size(); i++) {
        for (int j = 0; j < cliqueMethods.size(); j++) {
            if (cliqueMethods[j].needsVertical && !seps[i].vertical) continue;
            Algo a;
            a.sep = i;
            a.clique = j;
            a.name = seps[i].name + "+" + cliqueMethods[j].name;
            a.folder = "output_" + lower(seps[i].name) + "_" + lower(cliqueMethods[j].name);
            algos.push_back(a);
        }
    }
}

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

    if (!fin.is_open()) {return false;}

    fin >> n >> r;

    points.assign(n, {0, 0});

    for (int i = 0; i < n; i++) {
        fin >> points[i].first >> points[i].second;
    }

    fin.close();

    sort(points.begin(), points.end());
    points.erase(unique(points.begin(), points.end()), points.end());

    return true;
}

// Child process: solve one combination on one data set and write time + result into a file
int childMain(int sepId, int cliqueId, int t, const string& outFile) {
    int n, r;
    vector<pair<int, int>> points;

    if (!readInput(t, n, r, points)) {return 1;}

    buildAlgos();

    auto start = high_resolution_clock::now();
    vector<pair<int, int>> result = solve(points, r, seps[sepId].fn, cliqueMethods[cliqueId].fn);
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

double runLimited(const Algo& algo, int t, vector<pair<int, int>>& result, long long& calls) {
    result.clear();
    calls = 0;

    char exe[MAX_PATH];
    GetModuleFileNameA(NULL, exe, MAX_PATH);

    string outFile = "tmp_result_" + to_string(algo.sep) + "_" + to_string(algo.clique) + ".txt";
    remove(outFile.c_str());

    string cmd = "\"" + string(exe) + "\" --child " + to_string(algo.sep) + " "
               + to_string(algo.clique) + " " + to_string(t) + " " + outFile;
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

    if (time > TIME_LIMIT) {
        result.clear();
        return INF;
    }

    return time;
}

int main(int argc, char* argv[]) {

    // Started as a child process by runLimited
    if (argc == 6 && string(argv[1]) == "--child") {
        return childMain(stoi(argv[2]), stoi(argv[3]), stoi(argv[4]), argv[5]);
    }

    buildAlgos();

    int m = algos.size();

    // Make sure the visualization folders exist
    for (int i = 0; i < m; i++) {
        filesystem::create_directories("Visualization/output/" + algos[i].folder);
    }

    // Data for the final summary
    vector<int> fastestCount(m, 0);     // on how many data sets the combination was the fastest
    vector<double> totalTime(m, 0.0);   // sum of the times, becomes inf if one run was inf
    vector<double> totalCalls(m, 0.0);  // sum of the calls, becomes inf if one run was inf
    int numSets = 0;                    // number of data sets that were processed

    cout << "Data set: " << DATA_SET << endl;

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

        string file = "/output_" + to_string(t) + ".svg";

        vector<vector<pair<int, int>>> results(m);
        vector<double> times(m, INF);
        vector<long long> calls(m, 0);

        // ---------------- Run all combinations ----------------
        for (int i = 0; i < m; i++) {
            times[i] = runLimited(algos[i], t, results[i], calls[i]);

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

            if (times[i] > TIME_LIMIT) {
                totalCalls[i] += INF;
            } else {
                totalCalls[i] += calls[i];
            }
        }


        if (best <= TIME_LIMIT) {
            for (int i = 0; i < m; i++) {
                if (times[i] == best){
                    fastestCount[i]++;
                }   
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

        // ---------------- Correctness check ----------------
        int refSize = -1;
        bool mismatch = false;

        for (int i = 0; i < m; i++) {
            if (times[i] > TIME_LIMIT) {continue;}

            if (refSize == -1) {
                refSize = results[i].size();
            } else if (refSize != (int)results[i].size()) {
                mismatch = true;
            }
        }

        if (mismatch) {
            cout << "WARNING: set sizes differ on input_" << t << ", one of the combinations is wrong" << endl;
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