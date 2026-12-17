#include "Cliques.h"

using namespace std;
using namespace Common;

namespace Cliques {

    static long long floorDiv(long long a, long long b) {
        long long q = a / b;
        if ((a % b != 0) && ((a < 0) != (b < 0))) q--;
        return q;
    }

    vector<vector<Pt>> Grid(const vector<Pt>& sep, int s, int r) {
        vector<vector<Pt>> cliques;

        if (sep.empty()) {
            return cliques;
        }

        // a half of the strip is at most r wide, so cells of height 1.73r are cliques
        long long h = max(1, 173 * r / 100);

        unordered_map<long long, int> added;

        for (int i = 0; i < sep.size(); i++) {
            long long cell = floorDiv(sep[i].second, h);

            // key = (cell, side): left disks get an even key, right disks an odd one
            long long key = 2 * cell + (sep[i].first >= s ? 1 : 0);

            auto it = added.find(key);

            if (it == added.end()) {
                added[key] = cliques.size();
                cliques.push_back({sep[i]});
            } else {
                cliques[it->second].push_back(sep[i]);
            }
        }

        // keep the cliques ordered by y, like the other clique methods
        sort(cliques.begin(), cliques.end(), [](const vector<Pt>& a, const vector<Pt>& b) {
            if (a[0].second != b[0].second) return a[0].second < b[0].second;
            return a[0].first < b[0].first;
        });

        return cliques;
    }
}