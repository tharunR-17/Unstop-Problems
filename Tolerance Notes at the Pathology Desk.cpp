#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class FenwickTree {
    int size;
    vector<int> tree;

public:
    FenwickTree(int n) : size(n), tree(n + 1, 0) {}

    void add(int idx, int val) {
        for (; idx <= size; idx += idx & -idx) {
            tree[idx] += val;
        }
    }

    int query(int idx) {
        int sum = 0;
        for (; idx > 0; idx -= idx & -idx) {
            sum += tree[idx];
        }
        return sum;
    }

    int rangeQuery(int left, int right) {
        if (left > right) return 0;
        return query(right) - query(left - 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    long long D;
    if (!(cin >> n >> D)) return 0;

    vector<long long> scores(n + 1);
    vector<long long> unique_scores;
    unique_scores.reserve(n);

    for (int i = 0; i < n; ++i) {
        int batch_id;
        long long score;
        cin >> batch_id >> score;
        scores[batch_id] = score;
        unique_scores.push_back(score);
    }

    // Coordinate compression
    sort(unique_scores.begin(), unique_scores.end());
    unique_scores.erase(unique(unique_scores.begin(), unique_scores.end()), unique_scores.end());

    int m = unique_scores.size();
    FenwickTree bit(m);

    long long total_pairs = 0;
    int busiest_batch = 1;
    int max_partners = 0;

    for (int b = 1; b <= n; ++b) {
        long long s = scores[b];

        // Find rank boundaries for [s - D, s + D]
        int left_rank = lower_bound(unique_scores.begin(), unique_scores.end(), s - D) - unique_scores.begin() + 1;
        int right_rank = upper_bound(unique_scores.begin(), unique_scores.end(), s + D) - unique_scores.begin();

        int partners = bit.rangeQuery(left_rank, right_rank);
        total_pairs += partners;

        if (partners > max_partners) {
            max_partners = partners;
            busiest_batch = b;
        }

        // Add current score's rank to the Fenwick Tree
        int current_rank = lower_bound(unique_scores.begin(), unique_scores.end(), s) - unique_scores.begin() + 1;
        bit.add(current_rank, 1);
    }

    cout << "Comparable pairs: " << total_pairs << "\n";
    cout << "Busiest batch: " << busiest_batch << ", earlier partners: " << max_partners << "\n";

    return 0;
}
