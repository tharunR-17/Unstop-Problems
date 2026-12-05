#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    // Optimize standard I/O operations for large inputs
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    long long w;
    if (!(cin >> n >> w)) return 0;

    vector<long long> t(n);
    vector<int> s(n);
    for (int i = 0; i < n; ++i) {
        cin >> t[i] >> s[i];
    }

    unordered_map<int, int> freq;
    freq.reserve(n);

    vector<int> tallies(n);
    int left = 0;
    int max_tally = -1;
    int best_idx = 1;

    for (int right = 0; right < n; ++right) {
        // Evict entries older than t[right] - w
        while (left < right && t[left] < t[right] - w) {
            freq[s[left]]--;
            left++;
        }

        // Count occurrences of the current species in memory
        int current_tally = freq[s[right]];
        tallies[right] = current_tally;

        // Strictly greater ensures we keep the earliest index on ties
        if (current_tally > max_tally) {
            max_tally = current_tally;
            best_idx = right + 1; // 1-based indexing
        }

        // Add current entry to recent memory
        freq[s[right]]++;
    }

    // Print results
    for (int i = 0; i < n; ++i) {
        cout << tallies[i] << (i + 1 == n ? "" : " ");
    }
    cout << "\n" << max_tally << " " << best_idx << "\n";

    return 0;
}
