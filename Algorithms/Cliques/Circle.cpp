#include "Cliques.h"

using namespace std;
using namespace Common;

#include "Cliques.h"

namespace Cliques {
    vector<vector<Pt>> Circles(const vector<Pt>& sepIn, int s, int r) {
        vector<Pt> sep = sepIn;
        sort(sep.begin(), sep.end(), [](const Pt& a, const Pt& b) {
            if (a.second != b.second) return a.second < b.second;
            return a.first < b.first;
        });

        vector<vector<Pt>> cliques;

        int i = 0;
        while (i < sep.size()) {
            vector<Pt> leftGrid, rightGrid;

            int y0 = sep[i].second;      // y of the first disk in this group
            int lastY = y0;              // y of the last disk in this group
            int minLeftX = INT_MAX;      // furthest left disk (left grid)
            int maxRightX = INT_MIN;     // furthest right disk (right grid)

            while (i < sep.size() && sep[i].second - y0 <= 173 * r / 100) {
                if (sep[i].first < s) {
                    leftGrid.push_back(sep[i]);
                    minLeftX = min(minLeftX, sep[i].first);
                } else {
                    rightGrid.push_back(sep[i]);
                    maxRightX = max(maxRightX, sep[i].first);
                }
                lastY = sep[i].second;
                i++;
            }

            if (!leftGrid.empty() && !rightGrid.empty()) {
                Pt worstLeft(minLeftX, y0);
                Pt worstRight(maxRightX, lastY);

                if (conflict(worstLeft, worstRight, r)){
                    if(leftGrid.size() > rightGrid.size()) {
                        for (int j = 0; j < rightGrid.size(); j++) {
                            leftGrid.push_back(rightGrid[j]);
                        }
                        cliques.push_back(move(leftGrid));
                    } else {
                        for (int j = 0; j < leftGrid.size(); j++) {
                            rightGrid.push_back(leftGrid[j]);
                        }
                        cliques.push_back(move(rightGrid));
                    }
                } else {
                    cliques.push_back(move(leftGrid));
                    cliques.push_back(move(rightGrid));
                }
            } else if (!leftGrid.empty()) {
                cliques.push_back(move(leftGrid));
            } else if (!rightGrid.empty()) {
                cliques.push_back(move(rightGrid));
            }
        }

        return cliques;
    }

}