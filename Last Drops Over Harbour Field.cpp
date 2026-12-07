#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <vector>
#include <utility>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int Q;
    if (!(cin >> Q)) return 0;

    // Min-heap storing {fuel, registration_number}
    priority_queue<pair<long long, long long>, vector<pair<long long, long long>>, greater<pair<long long, long long>>> pq;
    
    // Maps active registration_number -> current_fuel
    unordered_map<long long, long long> active_fuel;
    active_fuel.reserve(Q);

    string cmd;
    while (Q--) {
        cin >> cmd;
        if (cmd == "ARRIVE") {
            long long r, f;
            cin >> r >> f;
            active_fuel[r] = f;
            pq.push({f, r});
        } else if (cmd == "REFUEL") {
            long long r, a;
            cin >> r >> a;
            active_fuel[r] += a;
            pq.push({active_fuel[r], r});
        } else if (cmd == "DIVERT") {
            long long r;
            cin >> r;
            active_fuel.erase(r);
        } else if (cmd == "LAND") {
            bool landed = false;
            while (!pq.empty()) {
                auto [f, r] = pq.top();
                auto it = active_fuel.find(r);
                
                // Check if this heap entry matches the aircraft's current state
                if (it != active_fuel.end() && it->second == f) {
                    cout << r << " " << f << "\n";
                    active_fuel.erase(it);
                    pq.pop();
                    landed = true;
                    break;
                }
                // Discard stale entry
                pq.pop();
            }
            if (!landed) {
                cout << "NONE\n";
            }
        }
    }

    return 0;
}
