#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

struct SegmentTree {
    int n;
    vector<long long> tree;

    SegmentTree(int n, const vector<long long>& initial_room) : n(n) {
        tree.resize(4 * n + 4, 0);
        build(1, 1, n, initial_room);
    }

    void build(int node, int start, int end, const vector<long long>& initial_room) {
        if (start == end) {
            tree[node] = initial_room[start];
            return;
        }
        int mid = start + (end - start) / 2;
        build(2 * node, start, mid, initial_room);
        build(2 * node + 1, mid + 1, end, initial_room);
        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int node, int start, int end, int idx, long long delta) {
        if (start == end) {
            tree[node] += delta;
            return;
        }
        int mid = start + (end - start) / 2;
        if (idx <= mid) {
            update(2 * node, start, mid, idx, delta);
        } else {
            update(2 * node + 1, mid + 1, end, idx, delta);
        }
        tree[node] = max(tree[2 * node], tree[2 * node + 1]);
    }

    int find_first(int node, int start, int end, long long w) {
        if (tree[node] < w) {
            return 0;
        }
        if (start == end) {
            return start;
        }
        int mid = start + (end - start) / 2;
        if (tree[2 * node] >= w) {
            return find_first(2 * node, start, mid, w);
        } else {
            return find_first(2 * node + 1, mid + 1, end, w);
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> initial_room(n + 1);
    long long total_room = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> initial_room[i];
        total_room += initial_room[i];
    }

    SegmentTree seg(n, initial_room);
    unordered_map<int, pair<int, long long>> active_bookings;

    int q;
    cin >> q;
    active_bookings.reserve(q);

    for (int i = 0; i < q; ++i) {
        string type;
        int id;
        cin >> type >> id;

        if (type == "IN") {
            long long w;
            cin >> w;
            int silo = seg.find_first(1, 1, n, w);
            if (silo != 0) {
                seg.update(1, 1, n, silo, -w);
                active_bookings[id] = {silo, w};
                total_room -= w;
            }
            cout << silo << "\n";
        } else if (type == "OUT") {
            auto it = active_bookings.find(id);
            if (it != active_bookings.end()) {
                int silo = it->second.first;
                long long w = it->second.second;
                seg.update(1, 1, n, silo, w);
                total_room += w;
                active_bookings.erase(it);
                cout << silo << "\n";
            } else {
                cout << 0 << "\n";
            }
        }
    }

    cout << "Remaining room: " << total_room << "\n";

    return 0;
}
