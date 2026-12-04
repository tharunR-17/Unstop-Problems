#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

struct Batch {
    long long expiry;
    long long units;

    // Min-heap comparator based on expiry day
    bool operator>(const Batch& other) const {
        return expiry > other.expiry;
    }
};

int main() {
    // Optimize standard I/O operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N)) return 0;

    // Map each medicine ID to a min-heap of its batches
    unordered_map<long long, priority_queue<Batch, vector<Batch>, greater<Batch>>> inventory;
    inventory.reserve(N);

    for (int i = 0; i < N; ++i) {
        char type;
        cin >> type;

        if (type == 'S') {
            long long day, medicine, units, expiry;
            cin >> day >> medicine >> units >> expiry;
            inventory[medicine].push({expiry, units});
        } else if (type == 'D') {
            long long day, medicine, needed;
            cin >> day >> medicine >> needed;

            long long served = 0;
            auto it = inventory.find(medicine);

            if (it != inventory.end()) {
                auto& pq = it->second;

                // Discard expired batches lazily
                while (!pq.empty() && pq.top().expiry < day) {
                    pq.pop();
                }

                // Fulfill request from nearest expiry batches
                while (!pq.empty() && needed > 0) {
                    Batch top_batch = pq.top();
                    pq.pop();

                    long long take = min(needed, top_batch.units);
                    served += take;
                    needed -= take;
                    top_batch.units -= take;

                    // If units remain in this batch, push it back
                    if (top_batch.units > 0) {
                        pq.push(top_batch);
                    }
                }
            }

            cout << served << " " << needed << "\n";
        }
    }

    return 0;
}
