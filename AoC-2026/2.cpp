/*
 *   Copyright (c) 2025 Duc Huu Nguyen
 *   All rights reserved.
 */

#include "../pch.hpp"
#include <vector>

int ans = 0;
string line;

map<char, int> m{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
map<char, int> m_cnt{{'r', 0}, {'o', 0}, {'y', 0},
                     {'g', 0}, {'b', 0}, {'v', 0}};
vector<char> v_char{'r', 'v', 'b', 'g', 'y', 'o'};

int get_dist(const char a, const char b) {
    if (a == b) {
        return 6;
    }
    return (m[b] - m[a] + 6) % 6;
}

void read_input() { getline(cin, line); }

void solve() {
    char c = 'r';

#ifdef PART1
    for (char p : line) {
        ans += get_dist(c, p);
        c = p;
    }
#else   // PART2
    for (char p : line) m_cnt[p]++;

    for (char p : v_char) {
        if (m_cnt[p] == 0) continue;

        ans += get_dist(c, p);
        ans += 6 * (m_cnt[p] - 1);
        c = p;
    }
#endif  // PART1
}

int main(int argc, char const *argv[]) {
    read_input();
    solve();
    LOG(ans);
    return 0;
}
