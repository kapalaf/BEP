#include "Cliques.h"

using namespace std;
using namespace Common;

namespace Cliques {

    vector<vector<Pt>> Singletons(const vector<Pt>& sepIn, int s, int r) {
        vector<Pt> sep = sepIn;

        vector<vector<Pt>> cliques;

        for (int i = 0; i < sep.size(); i++) {
            cliques.push_back({sep[i]});
        }

        return cliques;
    }
}