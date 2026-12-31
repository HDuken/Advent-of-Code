# Advent of Code 2026

<div align="center">
    <img src="https://img.shields.io/badge/Stars%20⭐-14/24-yellow">
</div>

![aoc2026](aoc2026.png)

## Day 7

- For part 1, recursively locate the points that the current location depends on, until reaching known coordinates
- For part 2, some locations are never defined, so recursion is not enough. Treat each line as a linear equation, then use Gaussian elimination to solve for X.

## Day 6

- For part 1, corners are the only lights with 2 neighbors. Run a breadth-first search from all of them at once, the middle light is the farthest from its nearest corner.
- For part 2, use the steps to 2 neighboring corners as coordinates. Then write the path from light 1 to 2026 as a mix of the paths 1 to 2 and 1 to 3; the same mix holds for the real coordinates.

## Day 5

- For both parts, create a function to compute output after pressing a button
- For part 2, maintain a set of all possible values. Similarly to bread-first search, treat a value as a node, extend that node with all buttons to have child nodes.

## Day 4

- For each length, maintain a substring as a template to compare with the full string

## Day 3

- Given the coordinates of a pair of trees, the coordinates of the other two can be derived.
- If the other two coordinates are trees in the map, then we have a square.

## Day 2

- Calculate the travel distance between 2 color waypoints with mod 6
- For part 2, count the occurances of each color waypoint; plus sorting them by the longest distance

## Day 1

- Have a map to store the IDs and their corresponding counts
- After reading the inputs, place them in an array/vector so that we can sort them by counts.
