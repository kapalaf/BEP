#include "Separators.h"

using namespace std;
using namespace Common;

namespace {

const double PI = acos(-1.0);
const double EPS = 1e-9;

// Rank of every disk, computed once on the full input
map<Pt, int> rankOf;

double signedDist(const Pt& p, const Pt& c, double angle) {
    double dx = p.first - c.first;
    double dy = p.second - c.second;

    return -dx * sin(angle) + dy * cos(angle);
}

Pt pivot(const vector<Pt>& pts, bool lowest) {
    Pt best = pts[0];

    for (int i = 1; i < pts.size(); i++) {
        bool better;

        if (lowest) {
            better = rankOf[pts[i]] < rankOf[best];
        } else {
            better = rankOf[pts[i]] > rankOf[best];
        }

        if (better) {
            best = pts[i];
        }
    }

    return best;
}

void computeRanks(const vector<Pt>& points, int r) {
    int n = points.size();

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
    for (int i = 0; i < n; i++) {order[i] = i;}

    stable_sort(order.begin(), order.end(), [&](int a, int b) {
        return degree[a] < degree[b];
    });

    rankOf.clear();
    for (int i = 0; i < n; i++) {
        rankOf[points[order[i]]] = i;
    }
}

Split degreeSplit(const vector<Pt>& pts, int r, bool lowest) {
    if (rankOf.empty()) {computeRanks(pts, r);}

    Pt c = pivot(pts, lowest);

    int bestDeg = 0;
    int bestSep = INT_MAX;
    int bestDiff = INT_MAX;

    for (int deg = 0; deg < 180; deg+=10) {
        double angle = deg * PI / 180.0;

        int sepCount = 0, leftCount = 0, rightCount = 0;

        for (int i = 0; i < pts.size(); i++) {
            double d = signedDist(pts[i], c, angle);

            if (fabs(d) <= r + EPS) {
                sepCount++;
            } else if (d < 0) {
                leftCount++;
            } else {
                rightCount++;
            }
        }

        int diff = abs(leftCount - rightCount);

        if (sepCount < bestSep || (sepCount == bestSep && diff < bestDiff)) {
            bestSep = sepCount;
            bestDiff = diff;
            bestDeg = deg;
        }
    }

    double angle = bestDeg * PI / 180.0;

    Split sp;
    sp.s = 0;
    sp.vertical = false;

    for (int i = 0; i < pts.size(); i++) {
        double d = signedDist(pts[i], c, angle);

        if (fabs(d) <= r + EPS) {
            sp.sep.push_back(pts[i]);
        } else if (d < 0) {
            sp.left.push_back(pts[i]);
        } else {
            sp.right.push_back(pts[i]);
        }
    }

    return sp;
}

}

namespace Separators {

    Split Lowest_Degree(const vector<Pt>& pts, int r, int depth) {
        return degreeSplit(pts, r, true);
    }

    Split Highest_Degree(const vector<Pt>& pts, int r, int depth) {
        return degreeSplit(pts, r, false);
    }
}