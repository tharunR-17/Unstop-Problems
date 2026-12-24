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

    vector<long long> depth(n);
    vector<int> species(n);
    for (int i = 0; i < n; ++i) {
        cin >> depth[i] >> species[i];
    }

    vector<int> freq(200001, 0);
    int distinct = 0;

    deque<int> max_dq, min_dq;
    int left = 0;
    int best_len = 0;
    int best_start = 1;

    for (int right = 0; right < n; ++right) {
        if (freq[species[right]] == 0) {
            ++distinct;
        }
        ++freq[species[right]];

        while (!max_dq.empty() && depth[max_dq.back()] <= depth[right]) {
            max_dq.pop_back();
        }
        max_dq.push_back(right);

        while (!min_dq.empty() && depth[min_dq.back()] >= depth[right]) {
            min_dq.pop_back();
        }
        min_dq.push_back(right);

        while (left <= right && (distinct > k || depth[max_dq.front()] - depth[min_dq.front()] > d)) {
            --freq[species[left]];
            if (freq[species[left]] == 0) {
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

        int cur_len = right - left + 1;
        if (cur_len > best_len) {
            best_len = cur_len;
            best_start = left + 1; // 1-based indexing
        }
    }

    cout << best_len << " " << best_start << "\n";
    return 0;
}
