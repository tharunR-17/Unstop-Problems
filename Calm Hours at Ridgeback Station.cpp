#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K, M;
    if (!(cin >> n >> K >> M)) return 0;

    vector<int> a(n);
    int max_val_possible = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        max_val_possible = max(max_val_possible, a[i]);
    }

    vector<int> freq(max_val_possible + 1, 0);
    deque<int> max_dq, min_dq;

    int best_len = 0;
    int best_start = 1;
    int best_min = a[0];
    int best_max = a[0];

    int L = 0;
    for (int R = 0; R < n; ++R) {
        freq[a[R]]++;

        while (!max_dq.empty() && a[max_dq.back()] <= a[R]) {
            max_dq.pop_back();
        }
        max_dq.push_back(R);

        while (!min_dq.empty() && a[min_dq.back()] >= a[R]) {
            min_dq.pop_back();
        }
        min_dq.push_back(R);

        // Shrink from the left until both trustworthiness and calmness hold
        while (L <= R) {
            bool too_frequent = (freq[a[R]] > M);
            bool too_wide = (a[max_dq.front()] - a[min_dq.front()] > K);

            if (!too_frequent && !too_wide) break;

            freq[a[L]]--;
            L++;

            while (!max_dq.empty() && max_dq.front() < L) {
                max_dq.pop_front();
            }
            while (!min_dq.empty() && min_dq.front() < L) {
                min_dq.pop_front();
            }
        }

        int current_len = R - L + 1;
        if (current_len > best_len) {
            best_len = current_len;
            best_start = L + 1;
            best_min = a[min_dq.front()];
            best_max = a[max_dq.front()];
        }
    }

    cout << best_len << " " << best_start << "\n";
    cout << best_min << " " << best_max << "\n";

    return 0;
}
