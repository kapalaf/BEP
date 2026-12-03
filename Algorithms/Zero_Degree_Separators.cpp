#include "Zero_Degree_Separators.h"
#include "Common.h"
#include <bits/stdc++.h>

using namespace std;
using namespace Common;

namespace {

typedef pair<int, int> Pt;

// Rank of every disk, computed once on the full input 
map<Pt, int> rankOf;


// Disk with the best (smallest) rank among the current points
Pt pivot(const vector<Pt>& pts) {
    Pt best = pts[0];

    for (int i = 1; i < pts.size(); i++) {
        if (rankOf[pts[i]] < rankOf[best]) {
            best = pts[i];
        }
    }

    return best;
}

vector<Pt> solve(const vector<Pt>& pts, int r);


vector<Pt> solve(const vector<Pt>& pts, int r) {
    if (pts.empty()) return {};

    // Separator goes through the disk with the lowest degree
    int s = pivot(pts).first;

    vector<Pt> sep, left, right;

    for (int i = 0; i < pts.size(); i++) {
        const Pt& p = pts[i];
        if (onSeparator(p, s, r)) {
            sep.push_back(p);
        }
        else if (p.first < s) {
            left.push_back(p);
        }
        else {
            right.push_back(p);
        }
    }

    vector<Pt> best, chosen;

    Solver rec = [&](const vector<Pt>& v) { return solve(v, r); };

    enumerate(singletons(sep), 0, chosen, left, right, best, r, rec, rec);

    return best;
}

}

vector<pair<int, int>> Zero_Degree_Separators::solve(
    const vector<pair<int, int>>& pts, int r) {

    vector<Pt> points = pts;

    int n = points.size();

    if (n == 0) {return {};}

    // ---- Preprocessing: rank disks by number of neighbours ----
    vector<int> degree(n, 0);

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (conflict(points[i], points[j], r)) {
                degree[i]++;
                degree[j]++;
            }
        }
    }

    vector<int> order(n);
    for (int i = 0; i < n; i++){
        order[i] = i;
    }

    stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return degree[a] < degree[b];
    });

    rankOf.clear();
    for (int i = 0; i < n; i++) {
        rankOf[points[order[i]]] = i;
    }


    return ::solve(points, r);
}