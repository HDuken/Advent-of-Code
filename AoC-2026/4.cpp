/*
 *   Copyright (c) 2025 Duc Huu Nguyen
 *   All rights reserved.
 */

#include "../pch.hpp"
#include <vector>

ll ans = 0;
vector<string> v_barcodes;
string long_barcode;

void read_input() {
    string line;
    while (getline(cin, line)) {
#ifndef PART2
        v_barcodes.push_back(line);
#else
        long_barcode += line;
#endif  // !PART2
    }
}

bool is_good(const int len, const string s) {
    string temp(len, '.');

    for (size_t id_substr = 0; id_substr < s.length() / len + 1; id_substr++) {
        for (size_t id_char = 0; id_char < len; id_char++) {
            int id_c = id_substr * len + id_char;
            if (id_c == s.length()) break;

            if (temp[id_char] == '.') {
                if (s[id_c] == '?') continue;
                else temp[id_char] = s[id_c];
            } else {
                if (s[id_c] == '?') continue;
                else {
                    if (temp[id_char] == s[id_c]) continue;
                    else return false;
                }
            }
        }
    }

    return true;
}

void solve() {
#ifndef PART2  // PART1
    for (string barcode : v_barcodes) {
        for (int len = 1; len < barcode.length() + 1; len++) {
            if (is_good(len, barcode)) {
                ans += len;
                break;
            }
        }
    }
#else   // PART2
    for (int len = 1; len < long_barcode.length() + 1; len++) {
        if (is_good(len, long_barcode)) {
            ans = len;
            return;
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
