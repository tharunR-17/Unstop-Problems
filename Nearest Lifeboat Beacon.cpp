#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <utility>

using namespace std;

const long long INF = 1e18;

struct Edge {
    int to;
    int weight;
};

int N, Q;
vector<vector<Edge>> adj;
vector<int> sub_sz;
vector<bool> removed;
vector<int> c_parent;
vector<int> c_depth;
long long dist_to_anc[20][200005];

using State = pair<long long, int>;
vector<priority_queue<State, vector<State>, greater<State>>> heaps;
vector<bool> online;

int get_size(int u, int p) {
    sub_sz[u] = 1;
    for (const auto& e : adj[u]) {
        if (e.to != p && !removed[e.to]) {
            sub_sz[u] += get_size(e.to, u);
        }
    }
    return sub_sz[u];
}

int get_centroid(int u, int p, int total_sz) {
    for (const auto& e : adj[u]) {
        if (e.to != p && !removed[e.to] && sub_sz[e.to] > total_sz / 2) {
            return get_centroid(e.to, u, total_sz);
        }
    }
    return u;
}

void compute_dists(int u, int p, int depth, long long d) {
    dist_to_anc[depth][u] = d;
    for (const auto& e : adj[u]) {
        if (e.to != p && !removed[e.to]) {
            compute_dists(e.to, u, depth, d + e.weight);
        }
    }
}

void build_centroid_tree(int u, int p, int depth) {
    int total_sz = get_size(u, -1);
    int c = get_centroid(u, -1, total_sz);

    c_parent[c] = p;
    c_depth[c] = depth;
    compute_dists(c, -1, depth, 0);

    removed[c] = true;
    for (const auto& e : adj[c]) {
        if (!removed[e.to]) {
            build_centroid_tree(e.to, c, depth + 1);
        }
    }
}

void activate_dock(int v) {
    int curr = v;
    while (curr != -1) {
        int d = c_depth[curr];
        heaps[curr].push({dist_to_anc[d][v], v});
        curr = c_parent[curr];
    }
}

State query_nearest(int v) {
    State best = {INF, -1};
    int curr = v;
    while (curr != -1) {
        while (!heaps[curr].empty() && !online[heaps[curr].top().second]) {
            heaps[curr].pop();
        }
        if (!heaps[curr].empty()) {
            State top = heaps[curr].top();
            int d = c_depth[curr];
            long long total_dist = dist_to_anc[d][v] + top.first;
            State candidate = {total_dist, top.second};
            if (candidate < best) {
                best = candidate;
            }
        }
        curr = c_parent[curr];
    }
    return best;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N >> Q)) return 0;

    string initial_status;
    cin >> initial_status;

    adj.resize(N + 1);
    for (int i = 0; i < N - 1; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    sub_sz.resize(N + 1);
    removed.assign(N + 1, false);
    c_parent.resize(N + 1);
    c_depth.resize(N + 1);
    heaps.resize(N + 1);
    online.assign(N + 1, false);

    build_centroid_tree(1, -1, 0);

    int active_count = 0;
    for (int i = 1; i <= N; ++i) {
        if (initial_status[i - 1] == '1') {
            online[i] = true;
            active_count++;
            activate_dock(i);
        }
    }

    for (int q = 0; q < Q; ++q) {
        char type;
        int v;
        cin >> type >> v;

        if (type == 'T') {
            if (online[v]) {
                online[v] = false;
                active_count--;
            } else {
                online[v] = true;
                active_count++;
                activate_dock(v);
            }
        } else if (type == 'F') {
            if (active_count == 0) {
                cout << "NONE\n";
            } else {
                State ans = query_nearest(v);
                cout << ans.second << " " << ans.first << "\n";
            }
        }
    }

    cout << "ACTIVE " << active_count << "\n";

    return 0;
}
