#include "Separators.h"

namespace Separators {
    Split Basic(const vector<Pt>& pts, int r, int depth) {
    return Common::verticalSplit(pts, (pts[pts.size() - 1].first + pts[0].first) / 2, r);
}
}