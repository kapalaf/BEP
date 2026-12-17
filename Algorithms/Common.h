#ifndef COMMON_H
#define COMMON_H

#include <bits/stdc++.h>
using namespace std;

namespace Common {

    typedef pair<int, int> Pt;
    typedef function<vector<Pt>(const vector<Pt>&)> Solver;

    extern long long recursiveCalls;

    struct Box {
        int minX, maxX, minY, maxY;
    };

    struct SepInfo {
        vector<Box> boxes;
        vector<char> touchL, touchR;
        vector<vector<char>> hitL, hitR, freeD;
        vector<int> isoDisk;          // per clique: index of an isolated disk, or -1
        vector<Pt> resL, resR;
        bool hasL = false, hasR = false;
    };

    vector<Pt> removeIsolated(vector<vector<Pt>>& cliques, SepInfo& info);

    bool conflict(const Pt& a, const Pt& b, int r);

    void partitionPoints(const vector<Pt>& pts, int s, int r,
                         vector<Pt>& sep,
                         vector<Pt>& left,
                         vector<Pt>& right);

    bool conflictInRange(const Pt& p, const vector<Pt>& v, int r);
    struct Split {
        vector<Pt> sep, left, right;
        int s;
        bool vertical;           
        bool horizontal=0;
    };

    Split verticalSplit(const vector<Pt>& pts, int s, int r);
    Split horizontalSplit(const vector<Pt>& pts, int s, int r);

    



    Box makeBox(const vector<Pt>& clique);
    bool boxNear(const Pt& p, const Box& b, int r);
    bool touches(const Box& b, const vector<Pt>& v, int r);
    void buildInfo(const vector<vector<Pt>>& cliques, const vector<Pt>& left,
                   const vector<Pt>& right, int r, SepInfo& info);

    bool boxFar(const Pt& p, const Box& b, int r); 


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
                      int rightHits);
}

#endif