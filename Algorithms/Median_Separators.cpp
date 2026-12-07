#include "Median_Separators.h"
#include "Common.h"
#include <bits/stdc++.h>

using namespace std;
using namespace Common;

namespace {

typedef pair<int, int> Pt;


vector<Pt> solve(const vector<Pt>& pts, int r);

vector<Pt> solve(const vector<Pt>& pts, int r) {
    if (pts.empty()) return {};

    int s = median(pts);

    vector<Pt> sep, left, right;

    partitionPoints(pts, s, r, sep, left, right);

    vector<Pt> best, chosen;

    Solver rec = [&](const vector<Pt>& v) { return solve(v, r); };

    SepInfo info;
    enumerate(singletons(sep), 0, chosen, left, right, best, r, rec, rec, info, 0, 0);

    return best;
}

}

vector<pair<int, int>> Median_Separators::solve(
    const vector<pair<int, int>>& pts, int r) {

    vector<Pt> points = pts;

    return ::solve(points, r);
}