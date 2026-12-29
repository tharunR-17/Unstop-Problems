#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M, K, Q;
    if (!(cin >> M >> K >> Q)) return 0;

    vector<long long> bit(M + 1, 0);
    vector<long long> bay_mass(M + 1, 0);
    long long total_mass = 0;

    auto add = [&](int idx, long long delta) {
        bay_mass[idx] += delta;
        total_mass += delta;
        for (; idx <= M; idx += idx & -idx) {
            bit[idx] += delta;
        }
    };

    // Highest power of 2 <= M for Fenwick tree binary lifting
    int max_pow2 = 1;
    while ((max_pow2 << 1) <= M) {
        max_pow2 <<= 1;
    }

    // Maps serial_number -> {bay, mass}
    unordered_map<int, pair<int, long long>> active;
    active.reserve(K + Q);

    for (int i = 0; i < K; ++i) {
        int s, b;
        long long w;
        cin >> s >> b >> w;
        active[s] = {b, w};
        add(b, w);
    }

    for (int q = 0; q < Q; ++q) {
        int type;
        cin >> type;

        if (type == 1) {
            int s, b;
            long long w;
            cin >> s >> b >> w;

            auto it = active.find(s);
            if (it != active.end()) {
                add(it->second.first, -it->second.second);
                it->second = {b, w};
            } else {
                active[s] = {b, w};
            }
            add(b, w);

        } else if (type == 2) {
            int s;
            cin >> s;

            auto it = active.find(s);
            if (it != active.end()) {
                add(it->second.first, -it->second.second);
                active.erase(it);
            }

        } else if (type == 3) {
            long long x;
            cin >> x;

            if (total_mass < x) {
                cout << "NONE\n";
                continue;
            }

            // Binary lifting to find the largest index with prefix sum < x
            int idx = 0;
            long long current_sum = 0;
            for (int step = max_pow2; step > 0; step >>= 1) {
                if (idx + step <= M && current_sum + bit[idx + step] < x) {
                    idx += step;
                    current_sum += bit[idx];
                }
            }

            int target_bay = idx + 1;
            long long surplus = (current_sum + bay_mass[target_bay]) - x;
            cout << target_bay << ' ' << surplus << '\n';
        }
    }

    return 0;
}
