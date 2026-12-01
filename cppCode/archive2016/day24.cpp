#include "fileReader.h"
#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>

using Coordinate = std::pair<int, int>;
struct CoordinateHash {
    std::size_t operator()(const std::pair<int, int>& a) const {
        return std::hash<int>()(a.first) ^ std::hash<int>()(a.second);
    }
};

int pointsOfInterest{ 0 };
auto puzzle{ readLines("inputs/2016/day24") };

std::unordered_map<int, Coordinate> coordinateMap;
void populateCoordinateMap() {
    for (int i{ 0 }; i < static_cast<int>(puzzle.size()); ++i) {
        for (int j{ 0 }; j < static_cast<int>(puzzle[i].size()); ++j) {
            char c{ puzzle[i][j] };
            if ('0' <= c && c <= '9') {
                coordinateMap[c - '0'] = Coordinate(i, j);
                pointsOfInterest++;
            }
        }
    }
}

const std::vector<std::pair<int, int>> neighbors{{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
int getNeighborWeight(int start, int end) {
    Coordinate endCoord{coordinateMap[end]};
    std::unordered_set<Coordinate, CoordinateHash> seen;
    std::queue<std::pair<Coordinate, int>> toVisit;

    int res{ INT_MAX };
    toVisit.push({coordinateMap[start], 0});
    while (!toVisit.empty()) {
        auto [curr, weight]{ toVisit.front() }; toVisit.pop();
        if (seen.contains(curr)) continue;
        seen.insert(curr);

        if (curr == endCoord) {
            res = std::min(res, weight);
            continue;
        }

        for (auto [dx, dy]: neighbors) {
            int nx{ curr.first + dx }, ny{ curr.second + dy };
            if (nx < 0 || nx >= static_cast<int>(puzzle.size()) || ny < 0 || ny >= static_cast<int>(puzzle[nx].size())) continue;
            if (puzzle[nx].at(ny) == '#') continue;
            toVisit.push({{nx, ny}, weight+1});
        }
    }
    return res;
}

std::vector<std::pair<int, int>> getNeighbors(int start) {
    std::vector<std::pair<int, int>> res;
    for (int i{ 0 }; i < pointsOfInterest; ++i) {
        if (i == start) continue;

        int weight{getNeighborWeight(start, i)};
        res.push_back(std::pair<int, int>(i, weight));
    }
    return res;
}

int tsp(std::vector<std::vector<int>>& graph, bool partTwo) {
    int FULL{ 1 << pointsOfInterest }, fullMask{ FULL - 1 };
    std::vector<std::vector<int>> dp(FULL, std::vector<int>(pointsOfInterest, INT_MAX));
    dp[1][0] = 0;

    for (int mask{ 1 }; mask < FULL; ++mask) {
        for (int i{ 0 }; i < pointsOfInterest; ++i) {
            if (!(mask & (1 << i))) continue;
            if (dp[mask][i] == INT_MAX) continue;

            for (int j{ 0 }; j < pointsOfInterest; ++j) {
                if (mask & (1 << j)) continue;

                int next{ mask | (1 << j) };
                dp[next][j] = std::min(dp[next][j], dp[mask][i] + graph[i][j]);
            }
        }
    }

    int res{INT_MAX};
    for (int i{ 0 }; i < pointsOfInterest; ++i) {
        if (dp[fullMask][i] != INT_MAX) {
            res = std::min(res, dp[fullMask][i] + ((partTwo) ? graph[i][0] : 0));
        }
    }
    return res;
}

int main() {
    populateCoordinateMap();

    std::unordered_map<int, std::vector<std::pair<int, int>>> graph;
    for (int i{ 0 }; i < pointsOfInterest; ++i) {
        auto neighbors{ getNeighbors(i) };
        graph[i] = neighbors;
    }

    std::vector<std::vector<int>> adjacencyList(pointsOfInterest, std::vector<int>(pointsOfInterest, 0));
    for (auto [x, coords]: graph) {
        for (auto [y, weight]: coords) {
            adjacencyList[x][y] = weight;
        }
    }

    int res{ tsp(adjacencyList, false) };
    std::cout << "(Part 1) Shortest distance: " << res << std::endl;
    int res2{ tsp(adjacencyList, true) };
    std::cout << "(Part 2) Shortest distance that returns: " << res2 << std::endl;

    return 0;
}
