#include <iostream>
#include <vector>
#include <string>

using namespace std;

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
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    if (!(cin >> q)) return 0;

    FenwickTree bit(q);
    vector<vector<int>> cargo_stacks(100001);

    int current_pos = 0;
    int active_wagons = 0;

    for (int i = 0; i < q; ++i) {
        string op;
        int c;
        cin >> op >> c;

        if (op == "IN") {
            ++current_pos;
            ++active_wagons;
            cargo_stacks[c].push_back(current_pos);
            bit.add(current_pos, 1);
        } else {
            if (cargo_stacks[c].empty()) {
                cout << "MISSING\n";
            } else {
                int idx = cargo_stacks[c].back();
                cargo_stacks[c].pop_back();

                // Number of active wagons standing between idx and the open end
                int effort = active_wagons - bit.query(idx);
                cout << effort << "\n";

                bit.add(idx, -1);
                --active_wagons;
            }
        }
    }

    return 0;
}
