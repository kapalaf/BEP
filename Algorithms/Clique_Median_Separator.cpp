#include "Clique_Median_Separator.h"
#include "Common.h"
#include <bits/stdc++.h>

using namespace std;
using namespace Common;

namespace {

typedef pair<int, int> Pt;

vector<Pt> solve(const vector<Pt>& pts, int r);


vector<vector<Pt>> buildCliques(vector<Pt> sep, int r) {
    sortByY(sep);

    vector<vector<Pt>> cliques;

    for (int i = 0; i < sep.size(); i++) {
        bool placed = false;

        if (!cliques.empty()) {
            vector<Pt>& cur = cliques.back();
            bool ok = true;

            for (int j = 0; j < cur.size(); j++) {
                if (!conflict(sep[i], cur[j], r)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                cur.push_back(sep[i]);
                placed = true;
            }
        }

        if (!placed) {
            cliques.push_back({sep[i]});
        }
    }

    return cliques;
}


vector<Pt> solve(const vector<Pt>& pts, int r) {
    if (pts.empty()) return {};

    int s = median(pts);

    vector<Pt> sep, left, right;

    partitionPoints(pts, s, r, sep, left, right);

    vector<vector<Pt>> cliques = buildCliques(sep, r);

    SepInfo info;
    buildInfo(cliques, left, right, r, info);

    vector<Pt> best, chosen;

    Solver rec = [&](const vector<Pt>& v) { return solve(v, r); };

    enumerate(cliques, 0, chosen, left, right, best, r, rec, rec, info, 0, 0);

    return best;
}

}

vector<pair<int, int>> Clique_Median_Separator::solve(
    const vector<pair<int, int>>& pts, int r) {

    vector<Pt> points = pts;


    return ::solve(points, r);
}
