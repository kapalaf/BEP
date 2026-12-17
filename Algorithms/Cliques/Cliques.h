#ifndef CLIQUES_H
#define CLIQUES_H

#include "../Common.h"

namespace Cliques {
    using Common::Pt;

    vector<vector<Pt>> Singletons(const vector<Pt>& sep, int s, int r);
    vector<vector<Pt>> Greedy(const vector<Pt>& sep, int s, int r);
    vector<vector<Pt>> Circles(const vector<Pt>& sep, int s, int r);
    vector<vector<Pt>> Grid(const vector<Pt>& sep, int s, int r);
    vector<vector<Pt>> Boxy(const vector<Pt>& sep, int s, int r);
}

#endif