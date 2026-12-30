#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

struct Node {
    int left = 0;
    int right = 0;
    int count = 0;
    long long sum = 0;
};

vector<Node> tree;

int update(int prev_node, int l, int r, int idx, long long val) {
    int curr = tree.size();
    tree.push_back(tree[prev_node]);
    tree[curr].count += 1;
    tree[curr].sum += val;

    if (l == r) {
        return curr;
    }

    int mid = l + (r - l) / 2;
    if (idx <= mid) {
        int next_left = update(tree[prev_node].left, l, mid, idx, val);
        tree[curr].left = next_left;
    } else {
        int next_right = update(tree[prev_node].right, mid + 1, r, idx, val);
        tree[curr].right = next_right;
    }
    return curr;
}

pair<long long, long long> query(int node_v, int node_pu, int l, int r, int k, const vector<long long>& vals) {
    if (l == r) {
        long long rating = vals[l - 1];
        return {rating * k, rating};
    }

    int mid = l + (r - l) / 2;
    int right_count = tree[tree[node_v].right].count - tree[tree[node_pu].right].count;

    if (k <= right_count) {
        return query(tree[node_v].right, tree[node_pu].right, mid + 1, r, k, vals);
    } else {
        long long right_sum = tree[tree[node_v].right].sum - tree[tree[node_pu].right].sum;
        auto res = query(tree[node_v].left, tree[node_pu].left, l, mid, k - right_count, vals);
        return {right_sum + res.first, res.second};
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    if (!(cin >> N >> Q)) return 0;

    vector<int> parent(N + 1, 0);
    vector<long long> rating(N + 1, 0);
    vector<vector<int>> adj(N + 1);
    vector<long long> vals;
    vals.reserve(N);

    int root = 1;
    for (int i = 0; i < N; ++i) {
        int s, p;
        long long r;
        cin >> s >> p >> r;
        parent[s] = p;
        rating[s] = r;
        vals.push_back(r);
        if (p == 0) {
            root = s;
        } else {
            adj[p].push_back(s);
        }
    }

    // Coordinate compression
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int M = vals.size();

    vector<int> comp_idx(N + 1);
    for (int i = 1; i <= N; ++i) {
        comp_idx[i] = lower_bound(vals.begin(), vals.end(), rating[i]) - vals.begin() + 1;
    }

    // Preallocate nodes: 1 dummy null node + ~20 nodes per update
    tree.reserve(N * 20 + 5);
    tree.push_back(Node{0, 0, 0, 0});

    vector<int> seg_root(N + 1, 0);
    vector<int> depth(N + 1, 0);

    // Iterative BFS to build persistent segment trees safely without stack overflow
    queue<int> q;
    q.push(root);
    depth[root] = 1;
    seg_root[root] = update(0, 1, M, comp_idx[root], rating[root]);

    while (!q.empty()) {
        int curr = q.front();
        q.pop();

        for (int nxt : adj[curr]) {
            depth[nxt] = depth[curr] + 1;
            seg_root[nxt] = update(seg_root[curr], 1, M, comp_idx[nxt], rating[nxt]);
            q.push(nxt);
        }
    }

    // Process queries
    for (int i = 0; i < Q; ++i) {
        int u, v, k;
        cin >> u >> v >> k;
        int pu = parent[u];
        int path_len = depth[v] - depth[pu];
        int actual_k = min(k, path_len);

        auto ans = query(seg_root[v], seg_root[pu], 1, M, actual_k, vals);
        cout << ans.first << " " << ans.second << "\n";
    }

    return 0;
}
