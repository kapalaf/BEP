#include "Separators.h"

using namespace std;
using namespace Common;

namespace {
    int medianY(const vector<Pt>& pts) {
        vector<int> ys(pts.size());
        for (int i = 0; i < pts.size(); i++) {
            ys[i] = pts[i].second;
        }

        nth_element(ys.begin(), ys.begin() + ys.size() / 2, ys.end());
        return ys[ys.size() / 2];
    }
}

namespace Separators {

    
    Split XYSplit(const vector<Pt>& pts, int r, int depth) {
        if (depth % 2 == 0) {
            return verticalSplit(pts, pts[pts.size() / 2].first, r);
        }

        return horizontalSplit(pts, medianY(pts), r);
    }


    Split SmallerSplit(const vector<Pt>& pts, int r, int depth) {
        Split sx = verticalSplit(pts, pts[pts.size() / 2].first, r);
        Split sy = horizontalSplit(pts, medianY(pts), r);

        if (sx.sep.size() <= sy.sep.size()) {
            return sx;
        } else {
            return sy;
        }
    }
}