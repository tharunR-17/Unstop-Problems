#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Cylinder {
    ll expiry, serial;

    bool operator>(const Cylinder& other) const {
        if (expiry != other.expiry)
            return expiry > other.expiry;

        return serial > other.serial;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Min-heap: smallest expiry, then smallest serial
    priority_queue<Cylinder, vector<Cylinder>,
                   greater<Cylinder>> pq;

    // Stores current information about cylinders on shelf
    unordered_map<ll, ll> active;

    ll total = 0;

    while (N--) {
        ll day;
        string type;

        cin >> day >> type;

        if (type == "ADD") {
            ll s, e;
            cin >> s >> e;

            active[s] = e;
            pq.push({e, s});
        }

        else if (type == "REFILL") {
            ll s, e;
            cin >> s >> e;

            auto it = active.find(s);

            if (it != active.end() && it->second >= day) {
                it->second = e;
                pq.push({e, s});
            }
        }

        else if (type == "RECALL") {
            ll s;
            cin >> s;

            active.erase(s);
        }

        else if (type == "ISSUE") {

            // Remove outdated, recalled or expired entries
            while (!pq.empty()) {
                auto top = pq.top();

                auto it = active.find(top.serial);

                if (it == active.end() ||
                    it->second != top.expiry ||
                    top.expiry < day) {

                    pq.pop();
                }
                else {
                    break;
                }
            }

            if (pq.empty()) {
                cout << day << " NONE\n";
            }
            else {
                auto top = pq.top();
                pq.pop();

                cout << day << " " << top.serial << "\n";

                active.erase(top.serial);
                total++;
            }
        }
    }

    cout << "TOTAL " << total << "\n";

    return 0;
}
