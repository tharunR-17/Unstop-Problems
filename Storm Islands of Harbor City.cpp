#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    int capacity;
};

struct Query {
    int s, w, idx;
};

class DSU {
    vector<int> parent, sz;
    vector<int> best;

    vector<long long> charge;

public:
    DSU(int n, vector<long long>& battery) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        best.resize(n + 1);
        charge = battery;

        for (int i = 1; i <= n; i++) {
            parent[i] = i;
            best[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        // Union by size
        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];

        // Find the preferred substation
        if (charge[best[b]] > charge[best[a]]) {
            best[a] = best[b];
        }
        else if (charge[best[b]] == charge[best[a]]) {
            best[a] = min(best[a], best[b]);
        }
    }

    pair<int, int> getAnswer(int x) {
        int root = find(x);

        return {sz[root], best[root]};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<long long> battery(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> battery[i];
    }

    vector<Edge> edges(m);

    for (int i = 0; i < m; i++) {
        cin >> edges[i].u
            >> edges[i].v
            >> edges[i].capacity;
    }

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        cin >> queries[i].s >> queries[i].w;
        queries[i].idx = i;
    }

    // Sort edges by descending capacity
    sort(edges.begin(), edges.end(),
         [](const Edge& a, const Edge& b) {
             return a.capacity > b.capacity;
         });

    // Sort queries by descending safety rating
    sort(queries.begin(), queries.end(),
         [](const Query& a, const Query& b) {
             return a.w > b.w;
         });

    DSU dsu(n, battery);

    vector<pair<int, int>> ans(q);

    int j = 0;

    for (const auto& query : queries) {

        // Activate all edges with capacity >= w
        while (j < m &&
               edges[j].capacity >= query.w) {

            dsu.unite(edges[j].u, edges[j].v);
            j++;
        }

        // Get component size and strongest battery
        ans[query.idx] = dsu.getAnswer(query.s);
    }

    // Print answers in original query order
    for (int i = 0; i < q; i++) {
        cout << ans[i].first << "/"
             << ans[i].second << '\n';
    }

    return 0;
}
