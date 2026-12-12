#include <iostream>
#include <vector>
#include <deque>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    long long d;
    if (!(cin >> n >> d >> m)) return 0;

    vector<int> species(n);
    vector<long long> weight(n);
    for (int i = 0; i < n; ++i) {
        cin >> species[i] >> weight[i];
    }

    vector<int> freq(100001, 0);
    deque<int> max_dq, min_dq;

    int left = 0;
    int best_len = 0;
    int best_start = 1;

    for (int right = 0; right < n; ++right) {
        int s = species[right];
        long long w = weight[right];

        freq[s]++;

        while (!max_dq.empty() && weight[max_dq.back()] <= w) {
            max_dq.pop_back();
        }
        max_dq.push_back(right);

        while (!min_dq.empty() && weight[min_dq.back()] >= w) {
            min_dq.pop_back();
        }
        min_dq.push_back(right);

        while (freq[s] > m || weight[max_dq.front()] - weight[min_dq.front()] > d) {
            freq[species[left]]--;
            if (max_dq.front() == left) max_dq.pop_front();
            if (min_dq.front() == left) min_dq.pop_front();
            left++;
        }

        int current_len = right - left + 1;
        if (current_len > best_len) {
            best_len = current_len;
            best_start = left + 1; // 1-based indexing
        }
    }

    cout << best_len << " " << best_start << "\n";
    return 0;
}
