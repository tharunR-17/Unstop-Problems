#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Rider {
    long long x, v;
    int id;
    bool operator<(const Rider& other) const {
        return x < other.x;
    }
};

struct Query {
    long long t;
    int q_idx;
};

struct Line {
    long long x, v;
    long long eval(long long t) const {
        return x + v * t;
    }
};

// Returns true if l2 is redundant (l1 catches l2 at or after l2 catches l3).
// Assumes l1.x < l2.x < l3.x and l1.v > l2.v > l3.v.
bool is_redundant(const Line& l1, const Line& l2, const Line& l3) {
    __int128 lhs = (__int128)(l2.x - l1.x) * (l2.v - l3.v);
    __int128 rhs = (__int128)(l3.x - l2.x) * (l1.v - l2.v);
    return lhs >= rhs;
}

// Returns true if l1 catches l2 at or before time t.
// Assumes l1.x < l2.x and l1.v > l2.v.
bool caught_up_by(const Line& l1, const Line& l2, long long t) {
    __int128 lhs = (__int128)(l1.v - l2.v) * t;
    __int128 rhs = (__int128)(l2.x - l1.x);
    return lhs >= rhs;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, Q;
    if (!(cin >> N >> Q)) return 0;

    vector<Rider> riders(N);
    for (int i = 0; i < N; ++i) {
        cin >> riders[i].x >> riders[i].v;
        riders[i].id = i + 1;
    }

    sort(riders.begin(), riders.end());

    vector<int> id_to_sorted(N + 1);
    for (int i = 0; i < N; ++i) {
        id_to_sorted[riders[i].id] = i;
    }

    vector<vector<Query>> queries_by_rider(N);
    for (int j = 0; j < Q; ++j) {
        int r;
        long long t;
        cin >> r >> t;
        queries_by_rider[id_to_sorted[r]].push_back({t, j});
    }

    vector<pair<long long, long long>> ans(Q);
    vector<Line> hull; // Lower envelope: speeds strictly decreasing from index 0 to back()
    int never_held_up = 0;

    for (int i = N - 1; i >= 0; --i) {
        Line cur = {riders[i].x, riders[i].v};

        // Rider is never held up if no one ahead is strictly slower
        if (hull.empty() || cur.v <= hull[0].v) {
            never_held_up++;
        }

        // Remove lines ahead that are faster than or equal to cur (cur stays below them for all t >= 0)
        while (!hull.empty() && hull.back().v >= cur.v) {
            hull.pop_back();
        }

        // Maintain lower convex hull invariant
        while (hull.size() >= 2 && is_redundant(cur, hull.back(), hull[hull.size() - 2])) {
            hull.pop_back();
        }

        hull.push_back(cur);

        for (const auto& q : queries_by_rider[i]) {
            // Transition times T_k (between hull[k] and hull[k-1]) increase as k goes from back() down to 1.
            // Find the largest k >= 1 where q.t < T_k; if none exists, hull[0] is active.
            int low = 1, high = (int)hull.size() - 1;
            int best_idx = 0;

            while (low <= high) {
                int mid = low + (high - low) / 2;
                if (caught_up_by(hull[mid], hull[mid - 1], q.t)) {
                    high = mid - 1;
                } else {
                    best_idx = mid;
                    low = mid + 1;
                }
            }

            ans[q.q_idx] = {hull[best_idx].v, hull[best_idx].eval(q.t)};
        }
    }

    cout << never_held_up << "\n";
    for (int j = 0; j < Q; ++j) {
        cout << ans[j].first << " " << ans[j].second << "\n";
    }

    return 0;
}
