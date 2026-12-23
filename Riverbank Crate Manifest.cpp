#include <iostream>
#include <vector>
#include <unordered_map>
#include <set>

using namespace std;

struct Shard {
    int rarity;
    int find_id;
    int style;

    bool operator<(const Shard& other) const {
        return rarity < other.rarity;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> styles(n);
    vector<int> rarities(n);
    for (int i = 0; i < n; ++i) cin >> styles[i];
    for (int i = 0; i < n; ++i) cin >> rarities[i];

    unordered_map<int, Shard> by_style;
    by_style.reserve(m * 2);
    set<Shard> crate;

    for (int i = 0; i < n; ++i) {
        Shard cur{rarities[i], i + 1, styles[i]};
        auto it = by_style.find(cur.style);

        if (it != by_style.end()) {
            if (cur.rarity > it->second.rarity) {
                crate.erase(it->second);
                crate.insert(cur);
                it->second = cur;
            }
        } else if ((int)crate.size() < m) {
            crate.insert(cur);
            by_style[cur.style] = cur;
        } else {
            auto min_it = crate.begin();
            if (cur.rarity > min_it->rarity) {
                by_style.erase(min_it->style);
                crate.erase(min_it);
                crate.insert(cur);
                by_style[cur.style] = cur;
            }
        }
    }

    cout << crate.size() << "\n";
    bool first = true;
    for (auto it = crate.rbegin(); it != crate.rend(); ++it) {
        if (!first) cout << ' ';
        cout << it->find_id;
        first = false;
    }
    cout << "\n";

    return 0;
}
