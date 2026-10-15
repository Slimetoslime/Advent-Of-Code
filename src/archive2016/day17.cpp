#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <queue>
#include <unordered_set>
#include <vector>
#include <algorithm>

int gridSize{ 4 };
const std::string prefix{ readLine("inputs/2016/day17") }; 
const std::string openDoors{ "bcdef" };
bool isOpen(int x, int y, char c) {
    if (x < 0 || y < 0 || x >= gridSize || y >= gridSize) return false;
    if (openDoors.contains(c)) return true;
    return false;
}

std::array<std::tuple<int, int, char, std::size_t>, 4> NEIGHBORS{ {{0, 1, 'D', 1}, {0, -1, 'U', 0}, {1, 0, 'R', 3}, {-1, 0, 'L', 2}} };
std::vector<std::tuple<int, int, std::string>> returnAvailableMoves(int x, int y, const std::string& currPath) {
    std::string pathHash{ md5(prefix + currPath).substr(0, 4) };

    std::vector<std::tuple<int, int, std::string>> res;
    for (const auto& [dx, dy, c, i]: NEIGHBORS) {
        int nx{ x + dx }, ny{ y + dy };
        if (isOpen(nx, ny, pathHash[i])) {
            res.push_back({nx, ny, currPath + c});
        }
    }

    return res;
}

std::tuple<std::string, int> findShortestPath() {
    std::queue<std::tuple<int, int, std::string>> toVisit;
    toVisit.push({0, 0, ""});

    std::string res;
    int longest{ -1 };
    while (!toVisit.empty()) {
        const auto [x, y, path]{ toVisit.front() }; toVisit.pop();
        if (x == gridSize-1 && y == gridSize-1) {
            if ((res == "\0") != (res.length() > path.length())) res = path;
            longest = std::max(longest, static_cast<int>(path.length()));
            continue;
        }

        for (auto neighbor: returnAvailableMoves(x, y, path)) {
            toVisit.push(neighbor);
        }
    }

    return {res, longest};
}

int main() {
    const auto [shortestPath, longestPathLength]{ findShortestPath() };

    std::cout << "(Part 1) Shortest path: " << shortestPath << std::endl;
    std::cout << "(Part 2) Longest path length: " << longestPathLength << std::endl;

    return 0;
}
