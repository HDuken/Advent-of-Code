/*
 *   Copyright (c) 2025 Duc Huu Nguyen
 *   All rights reserved.
 */

#include "../pch.hpp"
#include <cstddef>
#include <map>
#include <set>
#include <string>
#include <vector>

ll ans = 0;
vector<string> v_buttons;

void read_input() {
    string line;
    while (cin >> line) {
        v_buttons.push_back(line);
    }
}

ll op(const ll input, const string command) {
    string s = to_string(input);
    ll output;
    ll a, b;

    if (command.length() == 3) {
        a = command[1] - '0';
        if (input == 0) output = a;
        else output = stoll(s + command[1]);
    } else if (command[1] == '*') {
        a = command[2] - '0';
        output = input * a;
    } else if (command[1] == '/') {
        a = command[2] - '0';
        output = input / a;
    } else if (command[2] == '-') {
        for (char &c : s)
            if (c == command[1]) c = command[4];
        output = stoll(s);
    } else if (command == "[oct]") {
        ostringstream oss;
        oss << oct << input;
        output = stoll(oss.str());
    } else if (command == "[bksp]") {
        if (input < 10) output = 0;
        else {
            s.pop_back();
            output = stoll(s);
        }
    }

    if (output > 9999) output = input;
    return output;
}

void solve() {
    set<ll> results;

#ifdef PART1
    for (size_t i = 0; i < v_buttons.size(); i++) {
        for (size_t j = 0; j < v_buttons.size(); j++) {
            for (size_t k = 0; k < v_buttons.size(); k++) {
                results.insert(
                    op(op(op(0, v_buttons[i]), v_buttons[j]), v_buttons[k]));
            }
        }
    }
#else   // PART2
    vector<ll> cur_vals;
    vector<ll> new_vals{0};
    map<ll, bool> m_val_exist;
    m_val_exist[0] = true;

    do {
        cur_vals = new_vals;
        new_vals.clear();

        for (ll cur_val : cur_vals) {
            for (string button : v_buttons) {
                ll val = op(cur_val, button);
                if (!m_val_exist[val]) {
                    m_val_exist[val] = 1;
                    results.insert(val);
                    new_vals.push_back(val);
                }
            }
        }
    } while (!new_vals.empty());

#endif  // PART1

    for (ll val : results) ans += val;
}

int main(int argc, char const *argv[]) {
    read_input();
    solve();
    LOG(ans);
    return 0;
}
