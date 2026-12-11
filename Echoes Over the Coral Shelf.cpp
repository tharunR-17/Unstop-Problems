#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

using i128 = __int128_t;

void print_i128(i128 n) {
    if (n == 0) {
        cout << 0;
        return;
    }
    if (n < 0) {
        cout << '-';
        n = -n;
    }
    string s;
    while (n > 0) {
        s += char('0' + (n % 10));
        n /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

struct Fenwick {
    int n;
    vector<i128> bit;

    Fenwick(int n) : n(n), bit(n + 2, 0) {}

    void add(int idx, i128 val) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += val;
        }
    }

    void range_add(int l, int r, i128 val) {
        if (l > r) return;
        add(l, val);
        add(r + 1, -val);
    }

    i128 query(int idx) const {
        i128 res = 0;
        for (; idx > 0; idx -= idx & -idx) {
            res += bit[idx];
        }
        return res;
    }
};

struct Query {
    int a, b, id;
};

vector<i128> solve_max(int n, const vector<long long>& A, const vector<Query>& queries) {
    vector<int> L(n + 1), R(n + 1);
    vector<int> st;
    st.reserve(n);

    for (int i = 1; i <= n; ++i) {
        while (!st.empty() && A[st.back()] <= A[i]) {
            st.pop_back();
        }
        L[i] = st.empty() ? 0 : st.back();
        st.push_back(i);
    }

    st.clear();
    for (int i = n; i >= 1; --i) {
        while (!st.empty() && A[st.back()] < A[i]) {
            st.pop_back();
        }
        R[i] = st.empty() ? n + 1 : st.back();
        st.push_back(i);
    }

    vector<vector<int>> expire(n + 2);
    for (int i = 1; i <= n; ++i) {
        expire[R[i]].push_back(i);
    }

    vector<vector<pair<int, int>>> by_b(n + 1);
    for (const auto& q : queries) {
        by_b[q.b].emplace_back(q.a, q.id);
    }

    // Cumulative sum at step r = r * (rate_m * a + rate_c) + (off_m * a + off_c)
    Fenwick rate_m(n), rate_c(n), off_m(n), off_c(n);

    auto apply_event = [&](int idx, int t, int sign) {
        int l_bound = L[idx] + 1;
        i128 v = (i128)A[idx] * sign;
        i128 mult = 1 - t;

        // 1. Queries starting at a <= L[idx] capture the entire [l_bound, idx] range
        if (l_bound - 1 >= 1) {
            i128 dc = v * (idx - l_bound + 1);
            rate_c.range_add(1, l_bound - 1, dc);
            off_c.range_add(1, l_bound - 1, dc * mult);
        }

        // 2. Queries starting at l_bound <= a <= idx capture [a, idx]
        i128 dm = -v;
        i128 dc = v * (idx + 1);
        rate_m.range_add(l_bound, idx, dm);
        rate_c.range_add(l_bound, idx, dc);
        off_m.range_add(l_bound, idx, dm * mult);
        off_c.range_add(l_bound, idx, dc * mult);
    };

    vector<i128> ans(queries.size(), 0);

    for (int r = 1; r <= n; ++r) {
        for (int idx : expire[r]) {
            apply_event(idx, r, -1);
        }
        apply_event(r, r, +1);

        for (auto [a, id] : by_b[r]) {
            i128 rm = rate_m.query(a);
            i128 rc = rate_c.query(a);
            i128 om = off_m.query(a);
            i128 oc = off_c.query(a);
            ans[id] = (i128)r * (rm * a + rc) + (om * a + oc);
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H;
    if (!(cin >> H)) return 0;

    vector<long long> A(1, 0);
    for (int h = 0; h < H; ++h) {
        int k;
        cin >> k;
        for (int j = 0; j < k; ++j) {
            long long val;
            cin >> val;
            A.push_back(val);
        }
    }

    int N = static_cast<int>(A.size()) - 1;

    int Q;
    cin >> Q;
    vector<Query> queries(Q);
    for (int i = 0; i < Q; ++i) {
        cin >> queries[i].a >> queries[i].b;
        queries[i].id = i;
    }

    vector<i128> sum_max = solve_max(N, A, queries);

    vector<long long> neg_A(N + 1);
    for (int i = 1; i <= N; ++i) {
        neg_A[i] = -A[i];
    }
    vector<i128> sum_neg_min = solve_max(N, neg_A, queries);

    i128 best_total = -1;
    int best_idx = 1;

    for (int i = 0; i < Q; ++i) {
        i128 swing = sum_max[i] + sum_neg_min[i];

        cout << "Span " << queries[i].a << " to " << queries[i].b << ": ";
        print_i128(swing);
        cout << '\n';

        if (swing > best_total) {
            best_total = swing;
            best_idx = i + 1;
        }
    }

    cout << "Heaviest inspection: #" << best_idx << " with total ";
    print_i128(best_total);
    cout << '\n';

    return 0;
}
