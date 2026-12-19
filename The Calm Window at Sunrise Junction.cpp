#include <iostream>
#include <vector>
#include <deque>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    long long d;
    if (!(cin >> n >> k >> d)) return 0;

    vector<int> cat(n);
    for (int i = 0; i < n; ++i) {
        cin >> cat[i];
    }

    vector<long long> load(n);
    for (int i = 0; i < n; ++i) {
        cin >> load[i];
    }

    vector<int> freq(100001, 0);
    int distinct = 0;

    deque<int> max_dq, min_dq;

    int best_len = 0;
    int best_l = 1;
    int best_r = 1;

    int left = 0;
    for (int right = 0; right < n; ++right) {
        // Add right element's category
        if (freq[cat[right]] == 0) {
            ++distinct;
        }
        ++freq[cat[right]];

        // Maintain decreasing deque for maximum load
        while (!max_dq.empty() && load[max_dq.back()] <= load[right]) {
            max_dq.pop_back();
        }
        max_dq.push_back(right);

        // Maintain increasing deque for minimum load
        while (!min_dq.empty() && load[min_dq.back()] >= load[right]) {
            min_dq.pop_back();
        }
        min_dq.push_back(right);

        // Shrink window from the left until both conditions hold
        while (distinct > k || load[max_dq.front()] - load[min_dq.front()] > d) {
            --freq[cat[left]];
            if (freq[cat[left]] == 0) {
                --distinct;
            }
            ++left;

            while (!max_dq.empty() && max_dq.front() < left) {
                max_dq.pop_front();
            }
            while (!min_dq.empty() && min_dq.front() < left) {
                min_dq.pop_front();
            }
        }

        // Update best window (strict '>' keeps the earliest start on ties)
        int cur_len = right - left + 1;
        if (cur_len > best_len) {
            best_len = cur_len;
            best_l = left + 1;   // Convert to 1-based indexing
            best_r = right + 1;
        }
    }

    cout << best_len << " " << best_l << " " << best_r << "\n";
    return 0;
}
