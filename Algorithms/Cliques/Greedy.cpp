#include "Cliques.h"

using namespace std;
using namespace Common;

#include "Cliques.h"

namespace Cliques {
    vector<vector<Pt>> Greedy(const vector<Pt>& sepIn, int s, int r) {
        vector<Pt> sep = sepIn;
        sort(sep.begin(), sep.end(), [](const Pt& a, const Pt& b) {
            if (a.second != b.second) return a.second < b.second;
            return a.first < b.first;
        });

        vector<vector<Pt>> cliques;

        for (int i = 0; i < sep.size(); i++) {
            bool placed = false;

            if (!cliques.empty()) {
                vector<Pt>& cur = cliques.back();
                bool ok = true;

                for (int j = 0; j < cur.size(); j++) {
                    if (!conflict(sep[i], cur[j], r)) {
                        ok = false;
                        break;
                    }
                }

                if (ok) {
                    cur.push_back(sep[i]);
                    placed = true;
                }
            }

            if (!placed) {
                cliques.push_back({sep[i]});
            }
        }

        return cliques;
    }

}