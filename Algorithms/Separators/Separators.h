#ifndef SEPARATORS_H
#define SEPARATORS_H

#include "../Common.h"

namespace Separators {
    using Common::Pt;
    using Common::Split;

    Split Median(const vector<Pt>& pts, int r, int depth);
    Split Basic(const vector<Pt>& pts, int r, int depth);
    Split Lowest_Degree(const vector<Pt>& pts, int r, int depth);
    Split Highest_Degree(const vector<Pt>& pts, int r, int depth);
    Split XYSplit(const vector<Pt>& pts, int r, int depth);
    Split SmallerSplit(const vector<Pt>& pts, int r, int depth);
}

#endif