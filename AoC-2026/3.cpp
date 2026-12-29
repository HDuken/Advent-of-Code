/*
 *   Copyright (c) 2025 Duc Huu Nguyen
 *   All rights reserved.
 */

#include "../pch.hpp"

ll ans = 0;
int n;
char m[150][150];

void read_input() {
    string line;
    int id_row = 0;
    while (getline(cin, line)) {
        n = line.length();
        for (size_t i = 0; i < n; i++) {
            m[id_row][i] = line[i];
        }
        id_row++;
    }
}

bool is_tree(const pii coord) {
    auto [id_row, id_col] = coord;
    if (id_row >= n || id_col >= n || id_row < 0 || id_col < 0) return false;
    if (m[id_row][id_col] == '.') return false;
    return true;
}

bool is_square(const pii p1, const pii p2) {
    pii p12 = p2 - p1;
    pii p14{-p12.ss, p12.ff};
    pii p3 = p1 + p12 + p14;
    pii p4 = p1 + p14;

    if (!is_tree(p3)) return false;
    if (!is_tree(p4)) return false;
    return true;
}

void solve() {
    for (size_t id_row = 0; id_row < n; id_row++) {
        for (size_t id_col = 0; id_col < n; id_col++) {
            if (m[id_row][id_col] == '.') continue;

            for (size_t id_row_2 = id_row + 1; id_row_2 < n; id_row_2++) {
                if (m[id_row_2][id_col] == '.') continue;

                pii p1{id_row, id_col};
                pii p2{id_row_2, id_col};
                if (is_square(p1, p2)) ans++;
            }
        }
    }

#if PART2
    for (size_t id_row = 0; id_row < n; id_row++) {
        for (size_t id_col = 0; id_col < n; id_col++) {
            if (m[id_row][id_col] == '.') continue;

            for (size_t id_row_2 = id_row + 1; id_row_2 < n; id_row_2++) {
                for (size_t id_col_2 = 0; id_col_2 < id_col; id_col_2++) {
                    if (m[id_row_2][id_col_2] == '.') continue;

                    pii p1{id_row, id_col};
                    pii p2{id_row_2, id_col_2};
                    if (is_square(p1, p2)) ans++;
                }
            }
        }
    }
#endif  // PART2
}

int main(int argc, char const *argv[]) {
    read_input();
    solve();
    LOG(ans);
    return 0;
}
