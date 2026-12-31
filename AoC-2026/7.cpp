/*
 *   Copyright (c) 2025 Duc Huu Nguyen
 *   All rights reserved.
 */

#include "../pch.hpp"
#include <map>
#include <string>
#include <vector>

pii ans;
stringstream ss;
#ifdef PART1
map<string, string> instructions;

pii locate(const string &location) {
    stringstream line(instructions[location]);
    string kind, word, a, b;
    pii p;
    char comma;

    line >> kind;
    if (kind == "between") {
        line >> a >> word >> b;
        return (locate(a) + locate(b)) / 2;
    }
    if (kind != "at") line.seekg(0);  // no keyword, starts with the offset
    line >> p.ff >> comma >> p.ss;
    if (line >> word >> a) p = p + locate(a);
    return p;
}
#else   // PART2
struct Equation {
    map<string, double> coeffs;
    double x = 0, y = 0;
};
vector<Equation> equations;

Equation to_equation(const string &location, const string &instruction) {
    stringstream line(instruction);
    string kind, word, a, b;
    char comma;
    Equation eq;

    line >> kind;
    if (kind == "between") {  // 2Z - X - Y = 0
        line >> a >> word >> b;
        eq.coeffs[location] = 2;
        eq.coeffs[a] -= 1;
        eq.coeffs[b] -= 1;
        return eq;
    }
    eq.coeffs[location] = 1;
    if (kind != "at") line.seekg(0);  // no keyword, starts with the offset
    line >> eq.x >> comma >> eq.y;
    if (line >> word >> a) eq.coeffs[a] -= 1;  // B - A = offset
    return eq;
}

void eliminate() {
    for (Equation &eq : equations) {
        if (eq.coeffs.empty()) continue;  // adds nothing new

        auto [unknown, pivot] =
            *max_element(all(eq.coeffs), [](auto &p, auto &q) {
                return abs(p.ss) < abs(q.ss);
            });

        for (Equation &other : equations) {
            if (&other == &eq || !other.coeffs.count(unknown)) continue;
            double factor = other.coeffs[unknown] / pivot;
            for (auto &[location, coeff] : eq.coeffs) {
                double &result = other.coeffs[location];
                result -= factor * coeff;
                if (abs(result) < 1e-9) other.coeffs.erase(location);
            }
            other.x -= factor * eq.x;
            other.y -= factor * eq.y;
        }
    }
}

pii locate(const string &location) {
    eliminate();
    for (const Equation &eq : equations) {
        if (eq.coeffs.size() != 1 || !eq.coeffs.count(location)) continue;
        double coeff = eq.coeffs.at(location);
        return pii(lround(eq.x / coeff), lround(eq.y / coeff));
    }
    cerr << location << " can't be determined" << endl;
    return pii();
}
#endif  // PART1

void read_input() {
    string line;
    string location, is, instruction;
    while (getline(cin, line)) {
        ss.clear();
        ss.str(line);
        ss >> location >> is >> ws;
        getline(ss, instruction);
#ifdef PART1
        instructions[location] = instruction;
#else   // PART2
        equations.push_back(to_equation(location, instruction));
#endif  // PART1
    }
}

void solve() {
#ifdef PART1
    ans = locate("SHOVEL");
#else   // PART2
    ans = locate("X");
#endif  // PART1
}

int main(int argc, char const *argv[]) {
    read_input();
    solve();
    LOG(ans);
    return 0;
}
