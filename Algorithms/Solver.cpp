#include "Solver.h"

vector<Pt> solve(const vector<Pt>& pts, int r,
                 const SeparatorFn& findSeparator,
                 const CliqueFn& buildCliques,
                 int depth) {

    if (pts.empty()) {return {};}

    Split sp = findSeparator(pts, r, depth);

    vector<Pt> sepIn = sp.sep;
    if (sp.horizontal) {
        for (int i = 0; i < sepIn.size(); i++) {
            swap(sepIn[i].first, sepIn[i].second);
        }
    }

    vector<vector<Pt>> cliques = buildCliques(sepIn, sp.s, r);

    if (sp.horizontal) {
        for (int i = 0; i < cliques.size(); i++) {
            for (int j = 0; j < cliques[i].size(); j++) {
                swap(cliques[i][j].first, cliques[i][j].second);
            }
        }
    }

    SepInfo info;
    buildInfo(cliques, sp.left, sp.right, r, info);

    vector<Pt> best, chosen;

    // isolated cliques: take their disk right away
    for (int i = 0; i < cliques.size(); i++) {
        if (info.isoDisk[i] != -1) {
            chosen.push_back(cliques[i][info.isoDisk[i]]);
        }
    }

    Solver rec = [&](const vector<Pt>& v) {
        return solve(v, r, findSeparator, buildCliques, depth + 1);
    };

    enumerate(cliques, 0, chosen, sp.left, sp.right, best, r, rec, rec, info, 0, 0);

    return best;
}