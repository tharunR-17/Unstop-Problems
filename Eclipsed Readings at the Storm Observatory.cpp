#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Bulletin {
    string label;
    int temp;
    int pressure;
    int id;
    int p_rank;
};

struct FenwickTree {
    int n;
    vector<int> tree;

    FenwickTree(int n) : n(n), tree(n + 1, 0) {}

    void add(int idx, int delta) {
        for (; idx <= n; idx += idx & -idx) {
            tree[idx] += delta;
        }
    }

    int query(int idx) const {
        int sum = 0;
        for (; idx > 0; idx -= idx & -idx) {
            sum += tree[idx];
        }
        return sum;
    }
};

int main() {
    // Optimize standard I/O operations for N <= 200,000
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<Bulletin> bulletins(n);
    vector<int> all_pressures;
    all_pressures.reserve(n);

    for (int i = 0; i < n; ++i) {
        cin >> bulletins[i].label >> bulletins[i].temp >> bulletins[i].pressure;
        bulletins[i].id = i;
        all_pressures.push_back(bulletins[i].pressure);
    }

    // 1. Coordinate compression for pressure values
    sort(all_pressures.begin(), all_pressures.end());
    all_pressures.erase(unique(all_pressures.begin(), all_pressures.end()), all_pressures.end());

    for (int i = 0; i < n; ++i) {
        bulletins[i].p_rank = int(lower_bound(all_pressures.begin(), all_pressures.end(), bulletins[i].pressure) - all_pressures.begin()) + 1;
    }

    // 2. Sort bulletins by temperature descending
    vector<Bulletin> sorted_b = bulletins;
    sort(sorted_b.begin(), sorted_b.end(), [](const Bulletin& a, const Bulletin& b) {
        return a.temp > b.temp;
    });

    // 3. Process in groups of equal temperature
    FenwickTree bit(all_pressures.size());
    vector<int> eclipse_counts(n, 0);

    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && sorted_b[j].temp == sorted_b[i].temp) {
            ++j;
        }

        // Query strictly lower pressure ranks among strictly warmer bulletins
        for (int k = i; k < j; ++k) {
            eclipse_counts[sorted_b[k].id] = bit.query(sorted_b[k].p_rank - 1);
        }

        // Insert current temperature group into the Fenwick tree
        for (int k = i; k < j; ++k) {
            bit.add(sorted_b[k].p_rank, 1);
        }

        i = j;
    }

    // 4. Output results in arrival order and find the earliest maximum
    int max_eclipsed = -1;
    int best_idx = 0;

    for (int idx = 0; idx < n; ++idx) {
        cout << eclipse_counts[idx] << (idx + 1 == n ? "" : " ");
        if (eclipse_counts[idx] > max_eclipsed) {
            max_eclipsed = eclipse_counts[idx];
            best_idx = idx;
        }
    }
    cout << "\n";
    cout << "Most eclipsed: " << bulletins[best_idx].label << " " << max_eclipsed << "\n";

    return 0;
}
