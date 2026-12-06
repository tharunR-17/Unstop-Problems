#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

constexpr int MOD = 1000000007;

struct FenwickRangeAdd {
    int n;
    vector<int> tree;

    explicit FenwickRangeAdd(int n) : n(n), tree(n + 2, 0) {}

    void add(int idx, int val) {
        for (++idx; idx <= n + 1; idx += idx & -idx) {
            tree[idx] += val;
            if (tree[idx] >= MOD) tree[idx] -= MOD;
        }
    }

    void range_add(int l, int r, int val) {
        if (l > r || val == 0) return;
        add(l, val);
        add(r + 1, MOD - val);
    }

    int point_query(int idx) const {
        int res = 0;
        for (++idx; idx > 0; idx -= idx & -idx) {
            res += tree[idx];
            if (res >= MOD) res -= MOD;
        }
        return res;
    }
};

struct DSU {
    vector<int> parent;

    explicit DSU(int n) : parent(n + 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void mark_done(int x) {
        parent[find(x)] = find(x + 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, s;
    if (!(cin >> n >> s)) return 0;
    --s;

    vector<long long> coords(n), radii(n);
    for (int i = 0; i < n; ++i) {
        cin >> coords[i] >> radii[i];
    }

    vector<int> left_bound(n), right_bound(n);
    for (int i = 0; i < n; ++i) {
        left_bound[i] = static_cast<int>(
            lower_bound(coords.begin(), coords.end(), coords[i] - radii[i]) - coords.begin());
        right_bound[i] = static_cast<int>(
            upper_bound(coords.begin(), coords.end(), coords[i] + radii[i]) - coords.begin()) - 1;
    }

    vector<int> dist(n, -1);
    vector<int> ways(n, 0);

    DSU dsu(n);
    FenwickRangeAdd bit(n);

    dist[s] = 0;
    ways[s] = 1;
    dsu.mark_done(s);

    vector<int> curr = {s};
    vector<int> nxt;

    while (!curr.empty()) {
        nxt.clear();
        for (int p : curr) {
            int d_next = dist[p] + 1;
            int r_p = right_bound[p];
            for (int idx = dsu.find(left_bound[p]); idx <= r_p; idx = dsu.find(idx + 1)) {
                dist[idx] = d_next;
                nxt.push_back(idx);
                dsu.mark_done(idx);
            }
        }

        if (nxt.empty()) break;

        for (int p : curr) {
            bit.range_add(left_bound[p], right_bound[p], ways[p]);
        }

        for (int v : nxt) {
            ways[v] = bit.point_query(v);
        }

        for (int p : curr) {
            bit.range_add(left_bound[p], right_bound[p], (MOD - ways[p]) % MOD);
        }

        curr.swap(nxt);
    }

    for (int i = 0; i < n; ++i) {
        cout << dist[i] << (i + 1 == n ? '\n' : ' ');
    }
    for (int i = 0; i < n; ++i) {
        cout << ways[i] << (i + 1 == n ? '\n' : ' ');
    }

    return 0;
}
