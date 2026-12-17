#ifndef SOLVER_H
#define SOLVER_H

#include "Common.h"

using namespace std;
using namespace Common;

typedef function<Split(const vector<Pt>&, int, int)> SeparatorFn;


typedef function<vector<vector<Pt>>(const vector<Pt>&, int, int)> CliqueFn;

vector<Pt> solve(const vector<Pt>& pts, int r,
                 const SeparatorFn& findSeparator,
                 const CliqueFn& buildCliques,
                 int depth = 0);

#endif