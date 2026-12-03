#include "Circle_Clique_Median_Separators.h"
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


vector<vector<Pt>> buildCliques(vector<Pt> sep, int s, int r) {
    sort(sep.begin(), sep.end(), [](const Pt& a, const Pt& b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    });

    vector<vector<Pt>> cliques;

    vector<Pt> leftClique, rightClique;
    long long y0 = -2*r;

    for (int i = 0; i < sep.size(); i++) {

        if (sep[i].second - y0 > r) {
            if (!leftClique.empty()){
                cliques.push_back(move(leftClique));
            }

            if (!rightClique.empty()){
                cliques.push_back(move(rightClique));
            }

            y0 = sep[i].second;
        }

        if (sep[i].first < s) {
            leftClique.push_back(sep[i]);
        } else {
            rightClique.push_back(sep[i]);
        }
    }

    if (!leftClique.empty()){
        cliques.push_back(move(leftClique));
    }

    if (!rightClique.empty()){
        cliques.push_back(move(rightClique));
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

vector<pair<int, int>> Circle_Clique_Median_Separator::solve(
    const vector<pair<int, int>>& pts, int r) {

    vector<Pt> points = pts;


    return ::solve(points, r);
}