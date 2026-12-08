#include <iostream>
#include <vector>
#include <deque>

using namespace std;

int main() {
    // Optimize standard I/O operations for large inputs (n <= 200,000)
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, M;
    long long K;
    if (!(cin >> n >> K >> M)) {
        return 0;
    }

    vector<long long> moisture(n);
    vector<int> variety(n);
    for (int i = 0; i < n; ++i) {
        cin >> moisture[i] >> variety[i];
    }

    // Frequency array for variety codes (1 <= variety code <= 100,000)
    vector<int> freq(100001, 0);
    int distinct = 0;

    deque<int> max_dq; // Monotonically decreasing indices for maximum moisture
    deque<int> min_dq; // Monotonically increasing indices for minimum moisture

    int left = 0;
    int best_len = 0;
    int best_start = 1;
    int best_end = 1;

    for (int right = 0; right < n; ++right) {
        // 1. Add current day's variety
        int v = variety[right];
        if (freq[v] == 0) {
            distinct++;
        }
        freq[v]++;

        // 2. Maintain decreasing deque for max moisture
        long long m = moisture[right];
        while (!max_dq.empty() && moisture[max_dq.back()] <= m) {
            max_dq.pop_back();
        }
        max_dq.push_back(right);

        // 3. Maintain increasing deque for min moisture
        while (!min_dq.empty() && moisture[min_dq.back()] >= m) {
            min_dq.pop_back();
        }
        min_dq.push_back(right);

        // 4. Shrink window from the left until both constraints are satisfied
        while (distinct > M || moisture[max_dq.front()] - moisture[min_dq.front()] > K) {
            int left_v = variety[left];
            freq[left_v]--;
            if (freq[left_v] == 0) {
                distinct--;
            }

            if (max_dq.front() == left) {
                max_dq.pop_front();
            }
            if (min_dq.front() == left) {
                min_dq.pop_front();
            }

            left++;
        }

        // 5. Update best result (strict '>' ensures earliest start day on ties)
        int curr_len = right - left + 1;
        if (curr_len > best_len) {
            best_len = curr_len;
            best_start = left + 1; // Convert 0-based index to 1-based day number
            best_end = right + 1;
        }
    }

    cout << "Longest stretch: " << best_len << " days, from day " 
         << best_start << " to day " << best_end << "\n";

    return 0;
}
