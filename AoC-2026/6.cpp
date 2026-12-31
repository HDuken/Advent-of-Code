/*
 *   Copyright (c) 2025 Duc Huu Nguyen
 *   All rights reserved.
 */

#include "../pch.hpp"
#include <map>
#include <queue>
#include <set>
#include <vector>

#ifdef PART1
int ans;
#else   // PART2
pii ans;
const pii LIGHT_1 = {47, 30}, LIGHT_2 = {29, 59}, LIGHT_3 = {56, 35};
#endif  // PART1

stringstream ss;
map<int, set<int>> neighbors;

void read_input() {
    string line;
    int light, neighbor;
    char separator;
    while (getline(cin, line)) {
        ss.clear();
        ss.str(line);
        ss >> light;
        while (ss >> separator >> neighbor) {
            neighbors[light].insert(neighbor);
            neighbors[neighbor].insert(light);
        }
    }
}

// Breadth-first search: steps from each light to its nearest start
map<int, int> count_steps(const vector<int> &starts) {
    map<int, int> steps;
    queue<int> to_visit;
    for (int start : starts) {
        steps[start] = 0;
        to_visit.push(start);
    }
    while (!to_visit.empty()) {
        int light = to_visit.front();
        to_visit.pop();
        for (int neighbor : neighbors[light]) {
            if (steps.count(neighbor)) continue;  // already reached
            steps[neighbor] = steps[light] + 1;
            to_visit.push(neighbor);
        }
    }
    return steps;
}

int cross(const pii &p, const pii &q) { return p.ff * q.ss - p.ss * q.ff; }

void solve() {
    // Corners are the only lights with 2 neighbors
    vector<int> corners;
    for (auto &[light, connected] : neighbors)
        if (connected.size() == 2) corners.push_back(light);

#ifdef PART1
    // The middle light is the farthest from its nearest corner
    map<int, int> steps = count_steps(corners);
    ans = corners[0];
    for (auto &[light, step] : steps)
        if (step > steps[ans]) ans = light;
#else   // PART2
    // Steps to 2 neighboring corners locate a light, opposite corners don't
    map<int, int> steps_a = count_steps({corners[0]});
    int b = steps_a[corners[1]] < steps_a[corners[2]] ? corners[1] : corners[2];
    map<int, int> steps_b = count_steps({b});
    auto from_light_1 = [&](int light) {
        return pii(steps_a.at(light) - steps_a.at(1),
                   steps_b.at(light) - steps_b.at(1));
    };

    // Write 1->2026 as a mix of 1->2 and 1->3 (Cramer's rule). The same mix
    // holds for the real coordinates, however the grid is rotated or flipped.
    pii to_2 = from_light_1(2), to_3 = from_light_1(3);
    pii to_target = from_light_1(2026);
    ans = LIGHT_1 + (cross(to_target, to_3) * (LIGHT_2 - LIGHT_1) +
                     cross(to_2, to_target) * (LIGHT_3 - LIGHT_1)) /
                        cross(to_2, to_3);
#endif  // PART1
}

int main(int argc, char const *argv[]) {
    read_input();
    solve();
    LOG(ans);
    return 0;
}
