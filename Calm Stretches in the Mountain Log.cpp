#include <iostream>
#include <vector>
#include <deque>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long d;
    if (!(cin >> n >> d)) return 0;

    vector<int> stations(n);
    for (int i = 0; i < n; ++i) {
        cin >> stations[i];
    }

    vector<long long> readings(n);
    for (int i = 0; i < n; ++i) {
        cin >> readings[i];
    }

    unordered_map<int, int> last_seen;
    last_seen.reserve(n * 2);

    deque<int> max_dq, min_dq;

    long long total_stretches = 0;
    int max_len = 0;
    int best_start = 1;
    int left = 0;

    for (int right = 0; right < n; ++right) {
        int st = stations[right];
        long long val = readings[right];

        // 1. Jump left past any duplicate station in [left, right]
        auto it = last_seen.find(st);
        if (it != last_seen.end() && it->second >= left) {
            left = it->second + 1;
        }
        last_seen[st] = right;

        // 2. Push current reading into monotonic deques
        while (!max_dq.empty() && readings[max_dq.back()] <= val) {
            max_dq.pop_back();
        }
        max_dq.push_back(right);

        while (!min_dq.empty() && readings[min_dq.back()] >= val) {
            min_dq.pop_back();
        }
        min_dq.push_back(right);

        // 3. Remove stale indices < left BEFORE checking the temperature spread
        while (!max_dq.empty() && max_dq.front() < left) {
            max_dq.pop_front();
        }
        while (!min_dq.empty() && min_dq.front() < left) {
            min_dq.pop_front();
        }

        // 4. Shrink window from the left until spread <= D
        while (!max_dq.empty() && !min_dq.empty() &&
               readings[max_dq.front()] - readings[min_dq.front()] > d) {
            ++left;
            while (!max_dq.empty() && max_dq.front() < left) {
                max_dq.pop_front();
            }
            while (!min_dq.empty() && min_dq.front() < left) {
                min_dq.pop_front();
            }
        }

        // 5. Update total calm stretches and earliest longest stretch
        int current_len = right - left + 1;
        total_stretches += current_len;

        if (current_len > max_len) {
            max_len = current_len;
            best_start = left + 1;
        }
    }

    cout << total_stretches << " " << max_len << " " << best_start << "\n";

    return 0;
}
