#include "Grid_Clique_Median_Separators.h"
#include "Common.h"
#include <bits/stdc++.h>

using namespace std;
using namespace Common;

namespace {

typedef pair<int, int> Pt;


int median(const vector<Pt>& pts) {
    return pts[pts.size() / 2].first;
}
vector<Pt> solve(const vector<Pt>& pts, int r);


vector<vector<Pt>> buildCliques(const vector<Pt>& sep, int s, int r) {
    vector<vector<Pt>> cliques;

    // square id -> position of its clique in cliques (already added squares)
    unordered_map<long long, int> added;

    if (sep.empty()) {
        return cliques;
    }

    for (int i = 0; i < sep.size(); i++) {
        long long square = 2 * sep[i].second / r;

        if (sep[i].first >= s) {
            square++;
        }

        if (added.find(square) == added.end()) {
            added[square] = cliques.size();
            cliques.push_back({sep[i]});
        } else {
            cliques[added[square]].push_back(sep[i]);
        }
    }

    return cliques;
}
vector<Pt> solve(const vector<Pt>& pts, int r) {
    if (pts.empty()) return {};

    int s = median(pts);

    vector<Pt> sep, left, right;

    for (int i = 0; i < pts.size(); i++) {
        if (onSeparator(pts[i], s, r)) {
            sep.push_back(pts[i]);
        }
        else if (pts[i].first < s) {
            left.push_back(pts[i]);
        }
        else {
            right.push_back(pts[i]);
        }
    }

    vector<vector<Pt>> cliques = buildCliques(sep, s, r);

    vector<Pt> best, chosen;

    Solver rec = [&](const vector<Pt>& v) { return solve(v, r); };

    enumerate(cliques, 0, chosen, left, right, best, r, rec, rec);

    return best;
}

}

vector<pair<int, int>> Grid_Clique_Median_Separator::solve(
    const vector<pair<int, int>>& pts, int r) {

    vector<Pt> points = pts;


    return ::solve(points, r);
}
