#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    // Optimize standard I/O operations for large logs
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int e;
    if (!(cin >> e)) return 0;

    vector<int> corridor;
    corridor.reserve(e);

    unordered_map<int, int> freq;
    freq.reserve(e);

    for (int i = 0; i < e; ++i) {
        char event_type;
        cin >> event_type;

        if (event_type == 'P') {
            int code;
            cin >> code;
            corridor.push_back(code);
            freq[code]++;
        } else if (event_type == 'R') {
            if (corridor.empty()) {
                cout << "EMPTY\n";
            } else {
                int departed_code = corridor.back();
                corridor.pop_back();

                auto it = freq.find(departed_code);
                if (--(it->second) == 0) {
                    freq.erase(it);
                }

                cout << departed_code << " " << freq.size() << "\n";
            }
        }
    }

    return 0;
}
