#include "Cliques.h"

using namespace std;
using namespace Common;

namespace Cliques {
        
    vector<vector<Pt>> Boxy(const vector<Pt>& sepIn, int s, int r) {
    vector<Pt> sep = sepIn;
    sort(sep.begin(), sep.end(), [](const Pt& a, const Pt& b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    });

    vector<vector<Pt>> cliques;

    int minX = 0, maxX = 0, minY = 0, maxY = 0;

    for (int i = 0; i < sep.size(); i++) {
        bool placed = false;

        if (!cliques.empty()) {
            vector<Pt>& cur = cliques.back();
            bool ok = false;

            // fast test: farthest corner of the box
            long long dx = max(abs((long long)sep[i].first - minX),
                               abs((long long)sep[i].first - maxX));
            long long dy = max(abs((long long)sep[i].second - minY),
                               abs((long long)sep[i].second - maxY));

            if (dx * dx + dy * dy <= 4LL * r * r) {
                ok = true;
            }
            else {
                // slow test: the same check as in Greedy
                ok = true;

                for (int j = 0; j < cur.size(); j++) {
                    if (!conflict(sep[i], cur[j], r)) {
                        ok = false;
                        break;
                    }
                }
            }

            if (ok) {
                cur.push_back(sep[i]);

                minX = min(minX, sep[i].first);
                maxX = max(maxX, sep[i].first);
                minY = min(minY, sep[i].second);
                maxY = max(maxY, sep[i].second);

                placed = true;
            }
        }

        if (!placed) {
            cliques.push_back({sep[i]});

            minX = maxX = sep[i].first;
            minY = maxY = sep[i].second;
        }
    }

    return cliques;
}
}