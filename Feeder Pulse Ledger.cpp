#include <iostream>
#include <vector>
#include <set>
#include <utility>

using namespace std;

const int LOG = 19;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<vector<pair<int, long long>>> adj(n + 1);
    vector<vector<int>> up(n + 1, vector<int>(LOG, 0));
    vector<int> depth(n + 1, 0);
    vector<long long> dist_root(n + 1, 0);

    for (int i = 2; i <= n; ++i) {
        int p;
        long long w;
        cin >> p >> w;
        adj[p].emplace_back(i, w);
        up[i][0] = p;
        depth[i] = depth[p] + 1;
        dist_root[i] = dist_root[p] + w;
    }

    // Build binary lifting table (p_i < i guarantees ancestors are already processed)
    for (int j = 1; j < LOG; ++j) {
        for (int i = 1; i <= n; ++i) {
            if (up[i][j - 1] != 0) {
                up[i][j] = up[up[i][j - 1]][j - 1];
            }
        }
    }

    // Iterative DFS to avoid recursion stack overflow on deep chains
    vector<int> tin(n + 1, 0);
    int timer = 0;
    vector<int> st = {1};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        tin[u] = ++timer;
        // Push children in reverse order to preserve standard DFS ordering
        for (int i = (int)adj[u].size() - 1; i >= 0; --i) {
            st.push_back(adj[u][i].first);
        }
    }

    auto get_lca = [&](int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOG; ++j) {
            if ((diff >> j) & 1) u = up[u][j];
        }
        if (u == v) return u;
        for (int j = LOG - 1; j >= 0; --j) {
            if (up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        }
        return up[u][0];
    };

    auto get_dist = [&](int u, int v) -> long long {
        int lca = get_lca(u, v);
        return dist_root[u] + dist_root[v] - 2LL * dist_root[lca];
    };

    int q;
    cin >> q;

    set<pair<int, int>> active; // Stores {tin[u], u}
    vector<bool> is_active(n + 1, false);
    long long cycle_sum = 0;

    for (int step = 0; step < q; ++step) {
        int u;
        cin >> u;

        if (!is_active[u]) {
            is_active[u] = true;
            auto [it, _] = active.emplace(tin[u], u);
            if (active.size() > 1) {
                auto prev_it = (it == active.begin()) ? prev(active.end()) : prev(it);
                auto next_it = (next(it) == active.end()) ? active.begin() : next(it);
                int L = prev_it->second;
                int R = next_it->second;
                cycle_sum += get_dist(L, u) + get_dist(u, R) - get_dist(L, R);
            }
        } else {
            is_active[u] = false;
            auto it = active.find({tin[u], u});
            if (active.size() > 1) {
                auto prev_it = (it == active.begin()) ? prev(active.end()) : prev(it);
                auto next_it = (next(it) == active.end()) ? active.begin() : next(it);
                int L = prev_it->second;
                int R = next_it->second;
                cycle_sum -= get_dist(L, u) + get_dist(u, R) - get_dist(L, R);
            }
            active.erase(it);
        }

        cout << (cycle_sum / 2) << '\n';
    }

    return 0;
}
