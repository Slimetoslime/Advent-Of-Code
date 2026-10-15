#include "fileReader.h"
#include "coordinate.h"
#include <iostream>
#include <string>
#include <unordered_set>
#include <array>

int day3() {
    auto puzzle{readLine("inputs/2015/day3.txt")};

    constexpr int nSantas{2};
    std::unordered_set<Coordinate, Coordinate> seen;
    std::unordered_set<Coordinate, Coordinate> seenTwo;
    int x{0}, y{0};
    std::array<Coordinate, nSantas> santasPosition{};
    seen.insert(Coordinate{0, 0});
    seenTwo.insert(Coordinate{0, 0});

    std::size_t i{0};
    for (char c: puzzle) {
        switch (c) {
            case '^': santasPosition[i].y++; y++; break;
            case 'v': santasPosition[i].y--; y--; break;
            case '>': santasPosition[i].x++; x++; break;
            case '<': santasPosition[i].x--; x--; break;
        }
        Coordinate pOne{x, y};
        seen.insert(pOne);
        seenTwo.insert(santasPosition[i]);

        i++;
        i %= nSantas;
    }

    std::cout << "(Part 1) Houses that received at least 1 present: " << seen.size() << std::endl;
    std::cout << "(Part 2) At least 1 present from Two Santas: " << seenTwo.size() << std::endl;

    return 0;
}
