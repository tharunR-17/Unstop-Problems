#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

struct Node {
    int cnt = 0;
    long long sum = 0;
    pair<long long, int> best = {-1, 0}; // {backlog, -buoy_id}
};

Node merge_nodes(const Node& a, const Node& b) {
    if (a.cnt == 0) return b;
    if (b.cnt == 0) return a;
    return {
        a.cnt + b.cnt,
        a.sum + b.sum,
        max(a.best, b.best)
    };
}

class SegmentTree {
    int n;
    vector<Node> tree;

public:
    SegmentTree(int n) : n(n), tree(4 * n + 4) {}

    void update(int idx, int l, int r, int pos, long long val, int buoy_id) {
        if (l == r) {
            tree[idx] = {1, val, {val, -buoy_id}};
            return;
        }
        int mid = l + (r - l) / 2;
        if (pos <= mid)
            update(2 * idx, l, mid, pos, val, buoy_id);
        else
            update(2 * idx + 1, mid + 1, r, pos, val, buoy_id);
        tree[idx] = merge_nodes(tree[2 * idx], tree[2 * idx + 1]);
    }

    Node query(int idx, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) {
            return tree[idx];
        }
        int mid = l + (r - l) / 2;
        if (qr <= mid)
            return query(2 * idx, l, mid, ql, qr);
        if (ql > mid)
            return query(2 * idx + 1, mid + 1, r, ql, qr);
        return merge_nodes(
            query(2 * idx, l, mid, ql, qr),
            query(2 * idx + 1, mid + 1, r, ql, qr)
        );
    }
};

struct Query {
    int v;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> backlog(n + 1);
    cin >> backlog[1];

    vector<vector<int>> adj(n + 1);
    for (int i = 2; i <= n; ++i) {
        int u;
        long long b;
        cin >> u >> b;
        adj[u].push_back(i);
        backlog[i] = b;
    }

    // Iterative DFS for Euler tour and tiers
    vector<int> tin(n + 1), tout(n + 1), tier(n + 1, 0);
    vector<int> edge_idx(n + 1, 0);
    vector<int> stk;
    stk.reserve(n);
    stk.push_back(1);

    int timer = 0;
    int max_tier = 0;

    while (!stk.empty()) {
        int u = stk.back();
        if (edge_idx[u] == 0) {
            tin[u] = ++timer;
            max_tier = max(max_tier, tier[u]);
        }
        if (edge_idx[u] < (int)adj[u].size()) {
            int nxt = adj[u][edge_idx[u]++];
            tier[nxt] = tier[u] + 1;
            stk.push_back(nxt);
        } else {
            tout[u] = timer;
            stk.pop_back();
        }
    }

    vector<vector<int>> by_tier(max_tier + 1);
    for (int i = 1; i <= n; ++i) {
        by_tier[tier[i]].push_back(i);
    }

    int q;
    cin >> q;
    vector<vector<Query>> queries_by_tier(max_tier + 1);
    for (int i = 0; i < q; ++i) {
        int v;
        long long r;
        cin >> v >> r;
        long long target = min((long long)max_tier, (long long)tier[v] + r);
        queries_by_tier[(int)target].push_back({v, i});
    }

    SegmentTree seg(n);
    vector<Node> ans(q);

    for (int d = 0; d <= max_tier; ++d) {
        for (int u : by_tier[d]) {
            seg.update(1, 1, n, tin[u], backlog[u], u);
        }
        for (const auto& qry : queries_by_tier[d]) {
            ans[qry.id] = seg.query(1, 1, n, tin[qry.v], tout[qry.v]);
        }
    }

    for (int i = 0; i < q; ++i) {
        cout << "buoys=" << ans[i].cnt
             << " total=" << ans[i].sum
             << " heaviest=" << -ans[i].best.second << '\n';
    }

    return 0;
}
