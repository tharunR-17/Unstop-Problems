#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const long long INF = 4e18;

struct Flight {
    long long arr;
    int l, r;
    bool operator>(const Flight& other) const {
        return arr > other.arr;
    }
};

struct SegTree {
    int n;
    vector<pair<long long, int>> tree;

    SegTree(int n, const vector<long long>& o) : n(n), tree(4 * n + 4, {-1, -1}) {
        build(1, 1, n, o);
    }

    void build(int node, int start, int end, const vector<long long>& o) {
        if (start == end) {
            tree[node] = {o[start], start};
            return;
        }
        int mid = (start + end) / 2;
        build(2 * node, start, mid, o);
        build(2 * node + 1, mid + 1, end, o);
        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    void remove(int node, int start, int end, int idx) {
        if (start == end) {
            tree[node] = {-1, -1};
            return;
        }
        int mid = (start + end) / 2;
        if (idx <= mid) remove(2 * node, start, mid, idx);
        else remove(2 * node + 1, mid + 1, end, idx);
        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    pair<long long, int> query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return {-1, -1};
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end) / 2;
        return max(query(2 * node, start, mid, l, r),
                   query(2 * node + 1, mid + 1, end, l, r));
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> a(n + 1);
    vector<long long> t(n + 1), o(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> t[i] >> o[i];
    }

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    priority_queue<Flight, vector<Flight>, greater<>> flights;

    for (int i = 0; i < k; ++i) {
        int x;
        long long s;
        cin >> x >> s;
        pq.push({max(s, o[x]), x});
    }

    SegTree seg(n, o);
    vector<int> nxt(n + 2);
    for (int i = 1; i <= n + 1; ++i) nxt[i] = i;

    auto find_next = [&](auto& self, int x) -> int {
        if (nxt[x] == x) return x;
        return nxt[x] = self(self, nxt[x]);
    };

    vector<long long> dist(n + 1, -1);

    auto settle = [&](int u, long long land_time) {
        dist[u] = land_time;
        seg.remove(1, 1, n, u);
        nxt[u] = find_next(find_next, u + 1);
        if (a[u] > 0) {
            int l = max(1, u - a[u]);
            int r = min(n, u + a[u]);
            flights.push({land_time + t[u], l, r});
        }
    };

    while (!pq.empty() || !flights.empty()) {
        long long t_pq = pq.empty() ? INF : pq.top().first;
        long long t_fl = flights.empty() ? INF : flights.top().arr;

        if (t_pq <= t_fl) {
            auto [land_time, u] = pq.top();
            pq.pop();
            if (dist[u] != -1) continue;
            settle(u, land_time);
        } else {
            auto [arr, l, r] = flights.top();
            flights.pop();

            // 1. Settle all unvisited strips in [l, r] with opening time >= arr
            while (true) {
                auto [max_o, v] = seg.query(1, 1, n, l, r);
                if (max_o < arr) break;
                settle(v, max_o);
            }

            // 2. Settle all remaining unvisited strips in [l, r] (all have opening time < arr)
            for (int v = find_next(find_next, l); v <= r; v = find_next(find_next, v)) {
                settle(v, arr);
            }
        }
    }

    int reached_count = 0;
    long long latest_time = -1;
    int latest_strip = -1;

    for (int i = 1; i <= n; ++i) {
        cout << dist[i] << (i == n ? '\n' : ' ');
        if (dist[i] != -1) {
            reached_count++;
            if (dist[i] > latest_time) {
                latest_time = dist[i];
                latest_strip = i;
            }
        }
    }

    cout << reached_count << ' ' << latest_strip << '\n';
    return 0;
}
