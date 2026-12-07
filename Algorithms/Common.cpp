#include "Common.h"

namespace Common {

    long long recursiveCalls = 0;

    void sortByY(vector<Pt>& sep) {
        sort(sep.begin(), sep.end(), [](const Pt& a, const Pt& b) {
            if (a.second != b.second) return a.second < b.second;
            return a.first < b.first;
        });
    }

    int median(const vector<Pt>& pts) {
        return pts[pts.size() / 2].first;
    }

    bool conflict(const Pt& a, const Pt& b, int r) {
        long long dx = a.first - b.first;
        long long dy = a.second - b.second;

        return dx * dx + dy * dy <= 4 * r * r;
    }

    void partitionPoints(const vector<Pt>& pts, int s, int r,
                     vector<Pt>& sep,
                     vector<Pt>& left,
                     vector<Pt>& right) {

        for (int i = 0; i < pts.size(); i++) {
            if (abs(pts[i].first - s) <= r) {
                sep.push_back(pts[i]);
            }
            else if (pts[i].first < s) {
                left.push_back(pts[i]);
            } else {
                right.push_back(pts[i]);
            }
        }
    }

    vector<vector<Pt>> singletons(const vector<Pt>& sep) {
        vector<vector<Pt>> cliques;

        for (int i = 0; i < sep.size(); i++) {
            cliques.push_back({sep[i]});
        }

        return cliques;
    }

    bool conflictInRange(const Pt& p, const vector<Pt>& v, int r) {

        int lo = lower_bound(v.begin(), v.end(), Pt(p.first - 2 * r, INT_MIN)) - v.begin();

        for (int i = lo; i < v.size() && v[i].first <= p.first + 2 * r; i++) {
            if (conflict(p, v[i], r)) return true;
        }

        return false;
    }




    Box makeBox(const vector<Pt>& clique) {
        Box b = {INT_MAX, INT_MIN, INT_MAX, INT_MIN};

        for (int i = 0; i < clique.size(); i++) {
            b.minX = min(b.minX, clique[i].first);
            b.maxX = max(b.maxX, clique[i].first);
            b.minY = min(b.minY, clique[i].second);
            b.maxY = max(b.maxY, clique[i].second);
        }

        return b;
    }

    // true if p could conflict with some point inside the box (conservative)
    bool boxNear(const Pt& p, const Box& b, int r) {
        long long dx = 0, dy = 0;

        if (p.first < b.minX) dx = (long long)b.minX - p.first;
        else if (p.first > b.maxX) dx = (long long)p.first - b.maxX;

        if (p.second < b.minY) dy = (long long)b.minY - p.second;
        else if (p.second > b.maxY) dy = (long long)p.second - b.maxY;

        return dx * dx + dy * dy <= 4LL * r * r;
    }

    // v must be sorted by x (same assumption as conflictInRange)
    bool touches(const Box& b, const vector<Pt>& v, int r) {
        int lo = lower_bound(v.begin(), v.end(), Pt(b.minX - 2 * r, INT_MIN)) - v.begin();

        for (int i = lo; i < v.size() && v[i].first <= b.maxX + 2 * r; i++) {
            if (boxNear(v[i], b, r)) return true;
        }

        return false;
    }

    void buildInfo(const vector<vector<Pt>>& cliques, const vector<Pt>& left,
                   const vector<Pt>& right, int r, SepInfo& info) {

        for (int i = 0; i < cliques.size(); i++) {
            Box b = makeBox(cliques[i]);

            info.boxes.push_back(b);
            info.touchL.push_back(touches(b, left, r));
            info.touchR.push_back(touches(b, right, r));
        }
    }

    bool isFree(const Pt& p, const vector<vector<Pt>>& cliques, int idx,
                   const vector<Pt>& left, const vector<Pt>& right, int r,
                   const SepInfo& info) {

        // only look at left/right if this clique can reach them at all
        if (info.touchL[idx] && conflictInRange(p, left, r)) return false;

        if (info.touchR[idx] && conflictInRange(p, right, r)) return false;

        for (int j = idx + 1; j < cliques.size(); j++) {
            // box too far away -> no disk of this clique can conflict with p
            if (!boxNear(p, info.boxes[j], r)) continue;

            for (int i = 0; i < cliques[j].size(); i++) {
                if (conflict(p, cliques[j][i], r)) return false;
            }
        }

        return true;
    }

    void enumerate(const vector<vector<Pt>>& cliques, int idx,
                      vector<Pt>& chosen,
                      const vector<Pt>& left,
                      const vector<Pt>& right,
                      vector<Pt>& best,
                      int r,
                      const Solver& solveLeft,
                      const Solver& solveRight,
                      SepInfo& info,
                      int leftHits,
                      int rightHits) {

        recursiveCalls++;

        if (idx == cliques.size()) {
            vector<Pt> resL, resR;

            if (leftHits == 0) {
                // nothing chosen can touch left -> same subproblem every time
                if (!info.hasL) {
                    info.resL = solveLeft(left);
                    info.hasL = true;
                }
                resL = info.resL;
            } else {
                vector<Pt> L;

                for (int i = 0; i < left.size(); i++) {
                    bool ok = true;

                    for (int j = 0; j < chosen.size(); j++) {
                        if (conflict(left[i], chosen[j], r)) {
                            ok = false;
                            break;
                        }
                    }

                    if (ok) L.push_back(left[i]);
                }

                resL = solveLeft(L);
            }

            if (rightHits == 0) {
                if (!info.hasR) {
                    info.resR = solveRight(right);
                    info.hasR = true;
                }
                resR = info.resR;
            } else {
                vector<Pt> R;

                for (int i = 0; i < right.size(); i++) {
                    bool ok = true;

                    for (int j = 0; j < chosen.size(); j++) {
                        if (conflict(right[i], chosen[j], r)) {
                            ok = false;
                            break;
                        }
                    }

                    if (ok) R.push_back(right[i]);
                }

                resR = solveRight(R);
            }

            int total = chosen.size() + resL.size() + resR.size();

            if (total > best.size()) {
                best = chosen;
                best.insert(best.end(), resL.begin(), resL.end());
                best.insert(best.end(), resR.begin(), resR.end());
            }

            return;
        }

        const vector<Pt>& clique = cliques[idx];

        int nl = leftHits;
        int nr = rightHits;

        if (info.touchL[idx] == true) {
            nl++;
        }

        if (info.touchR[idx] == true) {
            nr++;
        }

        for (int k = 0; k < clique.size(); k++) {
            bool ok = true;

            for (int i = 0; i < chosen.size(); i++) {
                if (conflict(clique[k], chosen[i], r)) {
                    ok = false;
                    break;
                }
            }

            if (ok && isFree(clique[k], cliques, idx, left, right, r, info)) {
                chosen.push_back(clique[k]);

                enumerate(cliques, idx + 1, chosen, left, right, best, r,
                             solveLeft, solveRight, info, nl, nr);

                chosen.pop_back();

                return;
            }
        }

        // Option 1: take nothing from this clique
        enumerate(cliques, idx + 1, chosen, left, right, best, r,
                     solveLeft, solveRight, info, leftHits, rightHits);

        // Option 2: take exactly one point from this clique
        for (int k = 0; k < clique.size(); k++) {
            bool ok = true;

            for (int i = 0; i < chosen.size(); i++) {
                if (conflict(clique[k], chosen[i], r)) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                chosen.push_back(clique[k]);

                enumerate(cliques, idx + 1, chosen, left, right, best, r,
                             solveLeft, solveRight, info, nl, nr);

                chosen.pop_back();
            }
        }
    }
}