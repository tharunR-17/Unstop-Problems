#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>

using namespace std;

const long long INF = 4e18;

struct Node {
    int min_slack;
    int lazy;
    pair<long long, int> min_pay; // {payment, deadline_day}
};

int n;
vector<Node> tree;
vector<priority_queue<long long, vector<long long>, greater<long long>>> day_heaps;

void build(int node, int start, int end) {
    tree[node].lazy = 0;
    if (start == end) {
        tree[node].min_slack = start;
        tree[node].min_pay = {INF, start};
        return;
    }
    int mid = (start + end) / 2;
    build(2 * node, start, mid);
    build(2 * node + 1, mid + 1, end);
    tree[node].min_slack = min(tree[2 * node].min_slack, tree[2 * node + 1].min_slack);
    tree[node].min_pay = min(tree[2 * node].min_pay, tree[2 * node + 1].min_pay);
}

void push(int node) {
    if (tree[node].lazy != 0) {
        int val = tree[node].lazy;
        tree[2 * node].min_slack += val;
        tree[2 * node].lazy += val;
        tree[2 * node + 1].min_slack += val;
        tree[2 * node + 1].lazy += val;
        tree[node].lazy = 0;
    }
}

void update_slack(int node, int start, int end, int l, int r, int val) {
    if (l > end || r < start) return;
    if (l <= start && end <= r) {
        tree[node].min_slack += val;
        tree[node].lazy += val;
        return;
    }
    push(node);
    int mid = (start + end) / 2;
    update_slack(2 * node, start, mid, l, r, val);
    update_slack(2 * node + 1, mid + 1, end, l, r, val);
    tree[node].min_slack = min(tree[2 * node].min_slack, tree[2 * node + 1].min_slack);
}

void update_leaf_pay(int node, int start, int end, int idx) {
    if (start == end) {
        long long top_val = day_heaps[idx].empty() ? INF : day_heaps[idx].top();
        tree[node].min_pay = {top_val, idx};
        return;
    }
    push(node);
    int mid = (start + end) / 2;
    if (idx <= mid) {
        update_leaf_pay(2 * node, start, mid, idx);
    } else {
        update_leaf_pay(2 * node + 1, mid + 1, end, idx);
    }
    tree[node].min_pay = min(tree[2 * node].min_pay, tree[2 * node + 1].min_pay);
}

// Find the smallest index >= l where slack == 0; returns -1 if none exists
int find_first_zero(int node, int start, int end, int l) {
    if (end < l || tree[node].min_slack > 0) return -1;
    if (start == end) return start;
    push(node);
    int mid = (start + end) / 2;
    int res = find_first_zero(2 * node, start, mid, l);
    if (res != -1) return res;
    return find_first_zero(2 * node + 1, mid + 1, end, l);
}

// Query minimum {payment, deadline_day} in range [l, r]
pair<long long, int> query_min_pay(int node, int start, int end, int l, int r) {
    if (l > end || r < start) return {INF, -1};
    if (l <= start && end <= r) return tree[node].min_pay;
    push(node);
    int mid = (start + end) / 2;
    return min(
        query_min_pay(2 * node, start, mid, l, r),
        query_min_pay(2 * node + 1, mid + 1, end, l, r)
    );
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (!(cin >> n)) return 0;

    vector<int> d(n);
    vector<long long> p(n);
    for (int i = 0; i < n; ++i) {
        long long raw_d;
        cin >> raw_d;
        d[i] = static_cast<int>(min<long long>(raw_d, n));
    }
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
    }

    tree.resize(4 * n + 4);
    day_heaps.resize(n + 1);
    build(1, 1, n);

    long long total_payment = 0;
    int accepted_count = 0;

    for (int i = 0; i < n; ++i) {
        int cur_d = d[i];
        long long cur_p = p[i];

        int tight_day = find_first_zero(1, 1, n, cur_d);
        if (tight_day == -1) {
            // Order fits without displacing any existing order
            update_slack(1, 1, n, cur_d, n, -1);
            day_heaps[cur_d].push(cur_p);
            update_leaf_pay(1, 1, n, cur_d);
            total_payment += cur_p;
            accepted_count++;
        } else {
            // Prefix [1, tight_day] is full; check if we can swap out a cheaper order
            auto [min_p, evict_d] = query_min_pay(1, 1, n, 1, tight_day);
            if (cur_p > min_p) {
                // Remove evicted order
                day_heaps[evict_d].pop();
                update_leaf_pay(1, 1, n, evict_d);
                update_slack(1, 1, n, evict_d, n, +1);

                // Insert new order
                update_slack(1, 1, n, cur_d, n, -1);
                day_heaps[cur_d].push(cur_p);
                update_leaf_pay(1, 1, n, cur_d);

                total_payment += (cur_p - min_p);
            }
        }
        cout << total_payment << "\n";
    }

    long long overall_min_pay = tree[1].min_pay.first;
    cout << accepted_count << " " << overall_min_pay << "\n";

    return 0;
}
