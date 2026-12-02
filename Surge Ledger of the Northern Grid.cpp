#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const long long INF = 4e18;

int N, Q;
vector<vector<int>> adj;
vector<long long> init_cap;
vector<int> parent, depth, heavy, head, pos, sz, inv_pos;
int timer = 0;

int dfs_sz(int u, int p, int d) {
    parent[u] = p;
    depth[u] = d;
    sz[u] = 1;
    int max_sz = 0;
    for (int v : adj[u]) {
        if (v == p) continue;
        int sub = dfs_sz(v, u, d + 1);
        sz[u] += sub;
        if (sub > max_sz) {
            max_sz = sub;
            heavy[u] = v;
        }
    }
    return sz[u];
}

void dfs_hld(int u, int h) {
    head[u] = h;
    pos[u] = ++timer;
    inv_pos[timer] = u;
    if (heavy[u] != 0) {
        dfs_hld(heavy[u], h);
    }
    for (int v : adj[u]) {
        if (v != parent[u] && v != heavy[u]) {
            dfs_hld(v, v);
        }
    }
}

struct Node {
    long long min_cap;
    long long lazy;
    int tripped_cnt;
};

vector<Node> seg;

void apply_sub(int idx, long long val) {
    if (seg[idx].min_cap < INF / 2) {
        seg[idx].min_cap -= val;
        seg[idx].lazy += val;
    }
}

void push(int idx) {
    if (seg[idx].lazy != 0) {
        apply_sub(idx * 2, seg[idx].lazy);
        apply_sub(idx * 2 + 1, seg[idx].lazy);
        seg[idx].lazy = 0;
    }
}

void pull(int idx) {
    seg[idx].min_cap = min(seg[idx * 2].min_cap, seg[idx * 2 + 1].min_cap);
    seg[idx].tripped_cnt = seg[idx * 2].tripped_cnt + seg[idx * 2 + 1].tripped_cnt;
}

void build(int idx, int l, int r) {
    seg[idx].lazy = 0;
    seg[idx].tripped_cnt = 0;
    if (l == r) {
        seg[idx].min_cap = init_cap[inv_pos[l]];
        return;
    }
    int mid = (l + r) / 2;
    build(idx * 2, l, mid);
    build(idx * 2 + 1, mid + 1, r);
    pull(idx);
}

int find_last_tripped(int idx, int l, int r, int ql, int qr) {
    if (ql > r || qr < l || seg[idx].tripped_cnt == 0) return 0;
    if (l == r) return l;
    push(idx);
    int mid = (l + r) / 2;
    int res = find_last_tripped(idx * 2 + 1, mid + 1, r, ql, qr);
    if (res != 0) return res;
    return find_last_tripped(idx * 2, l, mid, ql, qr);
}

// Step 1: Subtract w across [ql, qr] exactly once
void range_subtract(int idx, int l, int r, int ql, int qr, long long w) {
    if (ql > r || qr < l || seg[idx].min_cap >= INF / 2) return;
    if (ql <= l && r <= qr) {
        apply_sub(idx, w);
        return;
    }
    push(idx);
    int mid = (l + r) / 2;
    range_subtract(idx * 2, l, mid, ql, qr, w);
    range_subtract(idx * 2 + 1, mid + 1, r, ql, qr, w);
    pull(idx);
}

// Step 2: Find all nodes in [ql, qr] with min_cap < 0 and disable them
void extract_tripped(int idx, int l, int r, int ql, int qr, int &cnt, int &top_node) {
    if (ql > r || qr < l || seg[idx].min_cap >= 0) return;
    if (l == r) {
        seg[idx].min_cap = INF;
        seg[idx].lazy = 0;
        seg[idx].tripped_cnt = 1;
        int u = inv_pos[l];
        cnt++;
        if (top_node == 0 || depth[u] < depth[top_node]) {
            top_node = u;
        }
        return;
    }
    push(idx);
    int mid = (l + r) / 2;
    extract_tripped(idx * 2, l, mid, ql, qr, cnt, top_node);
    extract_tripped(idx * 2 + 1, mid + 1, r, ql, qr, cnt, top_node);
    pull(idx);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> N >> Q)) return 0;

    adj.resize(N + 1);
    init_cap.resize(N + 1);
    parent.resize(N + 1);
    depth.resize(N + 1);
    heavy.assign(N + 1, 0);
    head.resize(N + 1);
    pos.resize(N + 1);
    sz.resize(N + 1);
    inv_pos.resize(N + 1);

    for (int i = 1; i <= N; ++i) {
        int p;
        cin >> init_cap[i] >> p;
        if (p != 0) {
            adj[p].push_back(i);
        }
    }

    dfs_sz(1, 0, 1);
    dfs_hld(1, 1);

    seg.resize(4 * N + 4);
    build(1, 1, N);

    while (Q--) {
        int v;
        long long w;
        cin >> v >> w;

        vector<pair<int, int>> segments;
        int curr = v;
        bool blocked_immediately = false;

        while (curr != 0) {
            int h = head[curr];
            int last_trip_pos = find_last_tripped(1, 1, N, pos[h], pos[curr]);
            if (last_trip_pos == 0) {
                segments.push_back({pos[h], pos[curr]});
                curr = parent[h];
            } else {
                if (last_trip_pos == pos[curr]) {
                    if (curr == v) blocked_immediately = true;
                } else {
                    segments.push_back({last_trip_pos + 1, pos[curr]});
                }
                break;
            }
        }

        if (blocked_immediately || segments.empty()) {
            cout << "0 0\n";
            continue;
        }

        int tripped_count = 0;
        int closest_to_intake = 0;

        for (auto &seg_range : segments) {
            range_subtract(1, 1, N, seg_range.first, seg_range.second, w);
            extract_tripped(1, 1, N, seg_range.first, seg_range.second, tripped_count, closest_to_intake);
        }

        cout << tripped_count << " " << closest_to_intake << "\n";
    }

    return 0;
}
