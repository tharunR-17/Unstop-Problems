#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>

using namespace std;

struct DSU {
    vector<int> parent;
    vector<int> sz;
    vector<int> min_farm;
    vector<long long> grain;

    DSU(int n, const vector<long long>& init_grain) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        min_farm.resize(n + 1);
        grain.resize(n + 1);
        for (int i = 1; i <= n; ++i) {
            parent[i] = i;
            min_farm[i] = i;
            grain[i] = init_grain[i];
        }
    }

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    int unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i == root_j)
            return -1;

        if (sz[root_i] < sz[root_j])
            swap(root_i, root_j);

        parent[root_j] = root_i;
        sz[root_i] += sz[root_j];
        grain[root_i] += grain[root_j];
        min_farm[root_i] = min(min_farm[root_i], min_farm[root_j]);
        return root_i;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<long long> init_grain(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> init_grain[i];
    }

    DSU dsu(n, init_grain);

    // Max-heap storing: (total_grain, -min_farm_number, root_id)
    priority_queue<tuple<long long, int, int>> pq;
    for (int i = 1; i <= n; ++i) {
        pq.emplace(dsu.grain[i], -dsu.min_farm[i], i);
    }

    for (int q = 0; q < m; ++q) {
        int type;
        cin >> type;

        if (type == 1) {
            int a, b;
            cin >> a >> b;
            int new_root = dsu.unite(a, b);
            if (new_root != -1) {
                pq.emplace(dsu.grain[new_root], -dsu.min_farm[new_root], new_root);
            }
        } else if (type == 2) {
            int a;
            long long v;
            cin >> a >> v;
            int root = dsu.find(a);
            dsu.grain[root] += v;
            pq.emplace(dsu.grain[root], -dsu.min_farm[root], root);
        } else if (type == 3) {
            while (!pq.empty()) {
                auto [g, neg_f, r] = pq.top();
                int f = -neg_f;
                // Check if this entry represents a valid, up-to-date root cooperative
                if (dsu.parent[r] == r && dsu.grain[r] == g && dsu.min_farm[r] == f) {
                    cout << "Leader " << f << ": " << g << "\n";
                    break;
                }
                pq.pop();
            }
        }
    }

    return 0;
}
