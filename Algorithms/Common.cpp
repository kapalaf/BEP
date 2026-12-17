#include "Common.h"

namespace Common {

    long long recursiveCalls = 0;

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

        Split verticalSplit(const vector<Pt>& pts, int s, int r) {
        Split sp;
        sp.s = s;
        sp.vertical = true;
        partitionPoints(pts, s, r, sp.sep, sp.left, sp.right);
        return sp;
    }

    Split horizontalSplit(const vector<Pt>& pts, int s, int r) {
        Split sp;
        sp.s = s;
        sp.vertical = false;
        sp.horizontal = true;

        for (int i = 0; i < pts.size(); i++) {
            if (abs(pts[i].second - s) <= r) sp.sep.push_back(pts[i]);
            else if (pts[i].second < s) sp.left.push_back(pts[i]);
            else sp.right.push_back(pts[i]);
        }

        return sp;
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

    bool boxNear(const Pt& p, const Box& b, int r) {
        long long dx = 0, dy = 0;

        if (p.first < b.minX) dx = (long long)b.minX - p.first;
        else if (p.first > b.maxX) dx = (long long)p.first - b.maxX;

        if (p.second < b.minY) dy = (long long)b.minY - p.second;
        else if (p.second > b.maxY) dy = (long long)p.second - b.maxY;

        return dx * dx + dy * dy <= 4LL * r * r;
    }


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


        info.hitL.resize(cliques.size());
        info.hitR.resize(cliques.size());
        info.freeD.resize(cliques.size());
        info.isoDisk.assign(cliques.size(), -1);

        for (int i = 0; i < cliques.size(); i++) {
            for (int k = 0; k < cliques[i].size(); k++) {
                const Pt& p = cliques[i][k];

                bool hl = info.touchL[i] && conflictInRange(p, left, r);
                bool hr = info.touchR[i] && conflictInRange(p, right, r);

                bool later = false, earlier = false;

                if (!hl && !hr) {
                    for (int j = i + 1; !later && j < cliques.size(); j++) {
                        if (!boxNear(p, info.boxes[j], r)) continue;

                        for (int q = 0; q < cliques[j].size(); q++) {
                            if (conflict(p, cliques[j][q], r)) {
                                later = true;
                                break;
                            }
                        }
                    }

                    // earlier cliques only matter for "isolated", not for "free"
                    for (int j = 0; !later && !earlier && j < i; j++) {
                        if (!boxNear(p, info.boxes[j], r)) continue;

                        for (int q = 0; q < cliques[j].size(); q++) {
                            if (conflict(p, cliques[j][q], r)) {
                                earlier = true;
                                break;
                            }
                        }
                    }
                }

                bool free = !hl && !hr && !later;

                if (free && !earlier && info.isoDisk[i] == -1) info.isoDisk[i] = k;

                info.hitL[i].push_back(hl);
                info.hitR[i].push_back(hr);
                info.freeD[i].push_back(free);
            }
        }
    }


    bool boxFar(const Pt& p, const Box& b, int r) {
        long long dx = max(llabs((long long)p.first  - b.minX), llabs((long long)p.first  - b.maxX));
        long long dy = max(llabs((long long)p.second - b.minY), llabs((long long)p.second - b.maxY));
        return dx * dx + dy * dy <= 4LL * r * r;
    }

    vector<Pt> removeIsolated(vector<vector<Pt>>& cliques, SepInfo& info) {
        vector<Pt> forced;

        vector<vector<Pt>> c;
        vector<Box> boxes;
        vector<char> tl, tr;
        vector<vector<char>> hl, hr, fd;

        for (int i = 0; i < cliques.size(); i++) {
            if (info.isoDisk[i] != -1) {
                forced.push_back(cliques[i][info.isoDisk[i]]);
                continue;
            }

            c.push_back(move(cliques[i]));
            boxes.push_back(info.boxes[i]);
            tl.push_back(info.touchL[i]);
            tr.push_back(info.touchR[i]);
            hl.push_back(move(info.hitL[i]));
            hr.push_back(move(info.hitR[i]));
            fd.push_back(move(info.freeD[i]));
        }

        cliques = move(c);
        info.boxes = move(boxes);
        info.touchL = move(tl);
        info.touchR = move(tr);
        info.hitL = move(hl);
        info.hitR = move(hr);
        info.freeD = move(fd);
        info.isoDisk.assign(cliques.size(), -1);

        return forced;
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

        while (idx < cliques.size() && info.isoDisk[idx] != -1) {
            idx++;
        }

        if (idx == cliques.size()) {
            vector<Pt> resL, resR;

            if (leftHits == 0) {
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

        for (int k = 0; k < clique.size(); k++) {
            if (!info.freeD[idx][k]) continue;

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
                          solveLeft, solveRight, info, leftHits, rightHits);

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
                          solveLeft, solveRight, info,
                          leftHits + info.hitL[idx][k],
                          rightHits + info.hitR[idx][k]);

                chosen.pop_back();
            }
        }
    }

}