#include <iostream>
#include <vector>
#include <deque>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    long long D;
    if (!(cin >> N >> K >> D)) return 0;

    vector<int> species(N);
    vector<long long> elev(N);
    for (int i = 0; i < N; ++i) {
        cin >> species[i] >> elev[i];
    }

    vector<int> freq(1000005, 0);
    int distinct = 0;

    deque<int> max_dq, min_dq;

    int L = 0;
    int best_len = 0, best_start = 1, best_end = 1;
    long long total = 0;

    for (int R = 0; R < N; ++R) {
        // Add species[R]
        if (freq[species[R]] == 0) {
            distinct++;
        }
        freq[species[R]]++;

        // Maintain monotonic deques for max and min elevation
        while (!max_dq.empty() && elev[max_dq.back()] <= elev[R]) {
            max_dq.pop_back();
        }
        max_dq.push_back(R);

        while (!min_dq.empty() && elev[min_dq.back()] >= elev[R]) {
            min_dq.pop_back();
        }
        min_dq.push_back(R);

        // Shrink window from the left until both rules hold
        while (distinct > K || (elev[max_dq.front()] - elev[min_dq.front()] > D)) {
            freq[species[L]]--;
            if (freq[species[L]] == 0) {
                distinct--;
            }
            if (!max_dq.empty() && max_dq.front() == L) {
                max_dq.pop_front();
            }
            if (!min_dq.empty() && min_dq.front() == L) {
                min_dq.pop_front();
            }
            L++;
        }

        int curr_len = R - L + 1;
        if (curr_len > best_len) {
            best_len = curr_len;
            best_start = L + 1; // 1-based indexing
            best_end = R + 1;
        }
        total += curr_len;
    }

    cout << "LONGEST " << best_len << " FROM " << best_start << " TO " << best_end << "\n";
    cout << "TOTAL " << total << "\n";

    return 0;
}
