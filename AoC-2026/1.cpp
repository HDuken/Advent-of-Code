/*
 *   Copyright (c) 2025 Duc Huu Nguyen
 *   All rights reserved.
 */

#include "../pch.hpp"
#include <algorithm>
#include <map>
#include <vector>

ll ans = 1;
map<ll, ll> m_ids;
// int n_row = 0, n_col = 0;
// pii ds[4] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
stringstream ss;

void read_input() {
    ll id;
    string line;
    while (getline(cin, line)) {
        ss.clear();
        ss.str(line);
        ss >> id;
        m_ids[id]++;
    }
}

void solve() {
    vector<pair<ll, ll>> pair_id_cnt;

    for (auto [id, cnt] : m_ids) {
        pair_id_cnt.push_back(pair<ll, ll>(id, cnt));
    }

#ifdef PART1
    sort(pair_id_cnt.begin(), pair_id_cnt.end(),
         [](const pair<ll, ll> &a, const pair<ll, ll> &b) {
             return a.second > b.second;  // descending
         });
#else                                     // PART2
    sort(pair_id_cnt.begin(), pair_id_cnt.end(),
         [](const pair<ll, ll> &a, const pair<ll, ll> &b) {
             return a.second < b.second;  // ascending
         });
#endif                                    // PART1

    for (size_t i = 0; i < 3; i++) {
        ans *= pair_id_cnt[i].ff;
    }
}

int main(int argc, char const *argv[]) {
    read_input();
    solve();
    LOG(ans);
    return 0;
}
