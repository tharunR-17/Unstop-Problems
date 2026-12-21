#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Star {
    string name;
    int64_t score;
};

struct Cand {
    int64_t score;
    int idx;
    int block;
};

static inline bool is_better(int64_t s1, int i1, int64_t s2, int i2) {
    if (s1 != s2) return s1 > s2;
    return i1 < i2; // stars are sorted by name, so smaller index == smaller name
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<Star> stars(n);
    for (int i = 0; i < n; ++i) {
        cin >> stars[i].name >> stars[i].score;
    }

    sort(stars.begin(), stars.end(), [](const Star& a, const Star& b) {
        return a.name < b.name;
    });

    const int B = 1024;
    const int num_blocks = (n + B - 1) / B;

    vector<int64_t> lazy(num_blocks, 0);
    vector<uint8_t> dirty(num_blocks, 1);
    vector<vector<int>> block_order(num_blocks);
    vector<int> block_ptr(num_blocks, 0);

    // Segment tree over blocks storing the best active candidate in each block
    int seg_size = 1;
    while (seg_size < num_blocks) seg_size <<= 1;
    const int64_t NEG_INF = -(1LL << 62);
    vector<Cand> seg(2 * seg_size, {NEG_INF, -1, -1});

    auto best_cand = [](const Cand& a, const Cand& b) -> Cand {
        if (a.idx == -1) return b;
        if (b.idx == -1) return a;
        return is_better(a.score, a.idx, b.score, b.idx) ? a : b;
    };

    auto set_leaf = [&](int b) {
        int node = seg_size + b;
        if (block_ptr[b] < static_cast<int>(block_order[b].size())) {
            int idx = block_order[b][block_ptr[b]];
            seg[node] = {stars[idx].score + lazy[b], idx, b};
        } else {
            seg[node] = {NEG_INF, -1, b};
        }
        for (node >>= 1; node >= 1; node >>= 1) {
            seg[node] = best_cand(seg[node << 1], seg[(node << 1) | 1]);
        }
    };

    auto query_seg = [&](int l, int r) -> Cand {
        Cand res = {NEG_INF, -1, -1};
        for (l += seg_size, r += seg_size; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) res = best_cand(res, seg[l++]);
            if (!(r & 1)) res = best_cand(res, seg[r--]);
        }
        return res;
    };

    auto rebuild_block = [&](int b) {
        int l = b * B;
        int r = min(n, (b + 1) * B);
        auto& ord = block_order[b];
        ord.resize(r - l);
        for (int i = l; i < r; ++i) ord[i - l] = i;
        sort(ord.begin(), ord.end(), [&](int i, int j) {
            if (stars[i].score != stars[j].score)
                return stars[i].score > stars[j].score;
            return i < j;
        });
        dirty[b] = 0;
        block_ptr[b] = 0;
        set_leaf(b);
    };

    // O(log n) prefix range lookup
    auto find_range = [&](const string& code) -> pair<int, int> {
        int m = static_cast<int>(code.size());
        auto it_l = lower_bound(stars.begin(), stars.end(), code,
                                [](const Star& s, const string& pref) {
                                    return s.name < pref;
                                });
        auto it_r = upper_bound(it_l, stars.end(), code,
                                [m](const string& pref, const Star& s) {
                                    return pref.compare(0, m, s.name, 0, m) < 0;
                                });
        return {static_cast<int>(it_l - stars.begin()),
                static_cast<int>(it_r - stars.begin()) - 1};
    };

    vector<int> touched_blocks;
    vector<pair<int64_t, int>> partial_cands;
    vector<int> result;

    for (int qi = 0; qi < q; ++qi) {
        string type, code;
        cin >> type;
        if (type == "BOOST") {
            int64_t delta;
            cin >> code >> delta;
            auto [l, r] = find_range(code);
            if (l > r) continue;

            int bl = l / B;
            int br = r / B;
            if (bl == br) {
                for (int idx = l; idx <= r; ++idx) stars[idx].score += delta;
                dirty[bl] = 1;
            } else {
                for (int idx = l; idx < (bl + 1) * B; ++idx) stars[idx].score += delta;
                dirty[bl] = 1;
                for (int b = bl + 1; b < br; ++b) {
                    lazy[b] += delta;
                    if (!dirty[b] && seg[seg_size + b].idx != -1) {
                        set_leaf(b);
                    }
                }
                for (int idx = br * B; idx <= r; ++idx) stars[idx].score += delta;
                dirty[br] = 1;
            }
        } else {
            int k;
            cin >> code >> k;
            auto [l, r] = find_range(code);
            if (l > r) {
                cout << "none\n";
                continue;
            }

            partial_cands.clear();
            touched_blocks.clear();

            int bl = l / B;
            int br = r / B;

            auto add_partial = [&](int lo, int hi) {
                int b = lo / B;
                int64_t lz = lazy[b];
                for (int idx = lo; idx <= hi; ++idx) {
                    partial_cands.push_back({stars[idx].score + lz, idx});
                }
            };

            int full_l = 1, full_r = 0;
            if (bl == br) {
                add_partial(l, r);
            } else {
                add_partial(l, (bl + 1) * B - 1);
                full_l = bl + 1;
                full_r = br - 1;
                for (int b = full_l; b <= full_r; ++b) {
                    if (dirty[b]) {
                        rebuild_block(b);
                    } else if (block_ptr[b] != 0) {
                        block_ptr[b] = 0;
                        set_leaf(b);
                    }
                }
                add_partial(br * B, r);
            }

            if (static_cast<int>(partial_cands.size()) > k) {
                nth_element(partial_cands.begin(), partial_cands.begin() + k, partial_cands.end(),
                            [](const auto& a, const auto& b) {
                                return is_better(a.first, a.second, b.first, b.second);
                            });
                partial_cands.resize(k);
            }
            sort(partial_cands.begin(), partial_cands.end(),
                 [](const auto& a, const auto& b) {
                     return is_better(a.first, a.second, b.first, b.second);
                 });

            int p_ptr = 0;
            int p_sz = static_cast<int>(partial_cands.size());
            result.clear();

            while (static_cast<int>(result.size()) < k) {
                bool has_p = (p_ptr < p_sz);
                Cand seg_top = (full_l <= full_r) ? query_seg(full_l, full_r) : Cand{NEG_INF, -1, -1};
                bool has_s = (seg_top.idx != -1);

                if (!has_p && !has_s) break;

                if (has_p && (!has_s ||
                    is_better(partial_cands[p_ptr].first, partial_cands[p_ptr].second,
                              seg_top.score, seg_top.idx))) {
                    result.push_back(partial_cands[p_ptr].second);
                    ++p_ptr;
                } else {
                    result.push_back(seg_top.idx);
                    int b = seg_top.block;
                    if (block_ptr[b] == 0) touched_blocks.push_back(b);
                    ++block_ptr[b];
                    set_leaf(b);
                }
            }

            // Reset only blocks whose pointers advanced
            for (int b : touched_blocks) {
                block_ptr[b] = 0;
                set_leaf(b);
            }

            for (size_t j = 0; j < result.size(); ++j) {
                if (j > 0) cout << ' ';
                int idx = result[j];
                cout << stars[idx].name << '=' << (stars[idx].score + lazy[idx / B]);
            }
            cout << '\n';
        }
    }

    return 0;
}
