#include <cstdint>
#include <iostream>
#include <set>
#include <unordered_map>
#include <utility>

using namespace std;

struct CustomHash {
    size_t operator()(uint64_t x) const {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int M;
    if (!(cin >> M)) return 0;

    // state: 1 = active, 2 = barred/withdrawn
    unordered_map<long long, uint8_t, CustomHash> state;
    unordered_map<long long, long long, CustomHash> pop;
    state.reserve(M * 2);
    pop.reserve(M * 2);

    // Stores {-popularity, code}
    set<pair<long long, long long>> board;

    for (int i = 0; i < M; ++i) {
        char type;
        cin >> type;

        if (type == 'V') {
            long long c, d;
            cin >> c >> d;

            uint8_t &st = state[c];
            if (st == 2) continue;

            long long &cur = pop[c];
            if (st == 1) {
                board.erase({-cur, c});
            } else {
                st = 1;
                cur = 0;
            }
            cur += d;
            board.insert({-cur, c});
        } else if (type == 'R') {
            long long c;
            cin >> c;

            uint8_t &st = state[c];
            if (st == 1) {
                board.erase({-pop[c], c});
                pop.erase(c);
            }
            st = 2;
        } else if (type == 'Q') {
            if (board.empty()) {
                cout << "NONE\n";
            } else {
                auto [neg_p, c] = *board.begin();
                cout << c << ' ' << -neg_p << '\n';
            }
        }
    }

    return 0;
}
