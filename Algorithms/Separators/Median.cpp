#include "Separators.h"

namespace Separators {
        Split Median(const vector<Pt>& pts, int r, int depth) {
        return Common::verticalSplit(pts, pts[pts.size() / 2].first, r);
}
}
