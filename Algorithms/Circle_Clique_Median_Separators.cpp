#include "Circle_Clique_Median_Separators.h"
#include "Common.h"
#include <bits/stdc++.h>

using namespace std;
using namespace Common;

namespace {

typedef pair<int, int> Pt;

vector<Pt> solve(const vector<Pt>& pts, int r);

vector<vector<Pt>> buildCliques(vector<Pt> sep, int s, int r) {
    sortByY(sep);

    vector<vector<Pt>> cliques;

    int i = 0;
    while (i < sep.size()) {
        vector<Pt> leftGrid, rightGrid;

        int y0 = sep[i].second;      // y of the first disk in this group
        int lastY = y0;              // y of the last disk in this group
        int minLeftX = INT_MAX;      // furthest left disk (left grid)
        int maxRightX = INT_MIN;     // furthest right disk (right grid)

        while (i < sep.size() && sep[i].second - y0 <= 173 * r / 100) {
            if (sep[i].first < s) {
                leftGrid.push_back(sep[i]);
                minLeftX = min(minLeftX, sep[i].first);
            } else {
                rightGrid.push_back(sep[i]);
                maxRightX = max(maxRightX, sep[i].first);
            }
            lastY = sep[i].second;
            i++;
        }

        if (!leftGrid.empty() && !rightGrid.empty()) {
            Pt worstLeft(minLeftX, y0);
            Pt worstRight(maxRightX, lastY);

            if (conflict(worstLeft, worstRight, r)){
                if(leftGrid.size() > rightGrid.size()) {
                    for (int j = 0; j < rightGrid.size(); j++) {
                        leftGrid.push_back(rightGrid[j]);
                    }
                    cliques.push_back(move(leftGrid));
                } else {
                    for (int j = 0; j < leftGrid.size(); j++) {
                        rightGrid.push_back(leftGrid[j]);
                    }
                    cliques.push_back(move(rightGrid));
                }
            } else {
                cliques.push_back(move(leftGrid));
                cliques.push_back(move(rightGrid));
            }
        } else if (!leftGrid.empty()) {
            cliques.push_back(move(leftGrid));
        } else if (!rightGrid.empty()) {
            cliques.push_back(move(rightGrid));
        }
    }

    return cliques;
}


vector<Pt> solve(const vector<Pt>& pts, int r) {
    if (pts.empty()) return {};

    int s = median(pts);

    vector<Pt> sep, left, right;

    partitionPoints(pts, s, r, sep, left, right);

    vector<vector<Pt>> cliques = buildCliques(sep, s, r);

    SepInfo info;
    buildInfo(cliques, left, right, r, info);

    vector<Pt> best, chosen;

    Solver rec = [&](const vector<Pt>& v) { return solve(v, r); };

    enumerate(cliques, 0, chosen, left, right, best, r, rec, rec, info, 0, 0);

    return best;
}

}

vector<pair<int, int>> Circle_Clique_Median_Separator::solve(
    const vector<pair<int, int>>& pts, int r) {

    vector<Pt> points = pts;

    return ::solve(points, r);
}