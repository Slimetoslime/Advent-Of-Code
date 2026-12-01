#include "fileReader.h"
#include <iostream>
#include <string>
#include <cmath>
#include <queue>
#include <unordered_set>
#include <vector>
#include <algorithm>

struct Location {
    int x{1}, y{1};

    bool operator==(const Location& o) const {
        return (x == o.x) && (y == o.y);
    }
};

struct LocationHash {
    std::size_t operator()(const Location& p) const {
        return p.x * 127 + p.y;
    }
};

int countOneBits(int x) {
    int res{ 0 };
    while (x != 0) {
        if (x % 2 == 1) res++;
        x = x >> 1;
    }
    return res;
}

std::unordered_set<Location, LocationHash> walls;
int puzzle{ std::stoi(readLine("inputs/2016/day13")) };
bool isWall(int x, int y) {
    int intermediate{ x*x + 3*x + 2*x*y + y + y*y + puzzle };
    int numberOfOnes{ countOneBits(intermediate) };
    if (numberOfOnes % 2 == 1) walls.insert(Location{x, y});
    return numberOfOnes % 2 == 1;
}

int main() {
    int endX{31}, endY{39};
    std::array<std::pair<int, int>, 4> NEIGHBORS{ {{0, 1}, {0, -1}, {1, 0}, {-1, 0}} };
    std::unordered_set<Location, LocationHash> seenInFifty;
    std::unordered_set<Location, LocationHash> seen;
    std::queue<std::pair<int, Location>> toVisit;

    toVisit.push({0, Location{}});
    int best{ INT_MAX };
    while (!toVisit.empty()) {
        auto [moves, curr]{ toVisit.front() }; toVisit.pop();
        if (curr.x < 0 || curr.y < 0) continue;
        if (seen.contains(curr)) continue;
        seen.insert(curr);

        if (curr.x == endX && curr.y == endY) {
            best = std::min(best, moves);
        }
        
        if (moves <= 50) seenInFifty.insert(curr);

        for (auto [dx, dy]: NEIGHBORS) {
            Location next{curr.x + dx, curr.y + dy};
            if (walls.contains(next)) continue;
            if (isWall(next.x, next.y)) continue;
            toVisit.push({moves+1, next});
        }
    }

    std::cout << "(Part 1) Shortest distance: " << best << std::endl;
    std::cout << "(Part 2) Number of locations visited in 50 moves: " << seenInFifty.size() << std::endl;

    return 0;
}
