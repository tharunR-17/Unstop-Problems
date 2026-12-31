#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

struct HeapNode {
    long long expiry;
    long long id;

    bool operator>(const HeapNode& other) const {
        if (expiry != other.expiry) {
            return expiry > other.expiry;
        }
        return id > other.id;
    }
};

struct BatchInfo {
    long long expiry;
    long long doses;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    if (!(cin >> Q)) return 0;

    priority_queue<HeapNode, vector<HeapNode>, greater<HeapNode>> pq;
    unordered_map<long long, BatchInfo> active_batches;
    active_batches.reserve(Q);

    for (int i = 0; i < Q; ++i) {
        long long day;
        char type;
        cin >> day >> type;

        if (type == 'A') {
            long long id, expiry, doses;
            cin >> id >> expiry >> doses;
            active_batches[id] = {expiry, doses};
            pq.push({expiry, id});
        } else if (type == 'R') {
            long long id;
            cin >> id;
            active_batches.erase(id);
        } else if (type == 'U') {
            long long needed;
            cin >> needed;

            long long taken = 0;
            long long last_id = -1;

            while (needed > 0 && !pq.empty()) {
                HeapNode top = pq.top();

                // Discard spoiled batches
                if (top.expiry < day) {
                    pq.pop();
                    active_batches.erase(top.id);
                    continue;
                }

                // Discard recalled or already emptied batches
                auto it = active_batches.find(top.id);
                if (it == active_batches.end() || it->second.doses <= 0) {
                    pq.pop();
                    continue;
                }

                long long take = min(needed, it->second.doses);
                needed -= take;
                taken += take;
                last_id = top.id;
                it->second.doses -= take;

                if (it->second.doses == 0) {
                    active_batches.erase(it);
                    pq.pop();
                }
            }

            cout << taken << " " << last_id << "\n";
        }
    }

    return 0;
}
