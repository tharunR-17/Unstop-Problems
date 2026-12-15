#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Batch {
    long long expiry;
    long long units;

    // Min-heap comparator: earliest expiry at the top
    bool operator>(const Batch& other) const {
        return expiry > other.expiry;
    }
};

int main() {
    // Optimize standard I/O operations for large inputs
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int E;
    if (!(cin >> E)) return 0;

    // Maximum drug code is 100,000
    vector<priority_queue<Batch, vector<Batch>, greater<Batch>>> pq(100001);

    long long total_waste = 0;
    long long last_day = 0;

    for (int i = 0; i < E; ++i) {
        char type;
        long long day;
        int drug;
        long long units;
        cin >> type >> day >> drug >> units;
        last_day = day;

        if (type == 'R') {
            long long expiry;
            cin >> expiry;
            pq[drug].push({expiry, units});
        } else if (type == 'Q') {
            // 1. Discard expired batches for this drug
            while (!pq[drug].empty() && pq[drug].top().expiry < day) {
                total_waste += pq[drug].top().units;
                pq[drug].pop();
            }

            // 2. Dispense from usable batches in order of earliest expiry
            long long needed = units;
            int batches_used = 0;

            while (needed > 0 && !pq[drug].empty()) {
                Batch curr = pq[drug].top();
                pq[drug].pop();
                batches_used++;

                if (curr.units > needed) {
                    curr.units -= needed;
                    needed = 0;
                    pq[drug].push(curr);
                } else {
                    needed -= curr.units;
                }
            }

            if (needed == 0) {
                cout << "FULL " << batches_used << "\n";
            } else {
                cout << "SHORT " << needed << "\n";
            }
        }
    }

    // 3. Account for any remaining batches expired before the final log entry's day
    for (int drug = 1; drug <= 100000; ++drug) {
        while (!pq[drug].empty()) {
            Batch curr = pq[drug].top();
            pq[drug].pop();
            if (curr.expiry < last_day) {
                total_waste += curr.units;
            }
        }
    }

    cout << "WASTE " << total_waste << "\n";

    return 0;
}
