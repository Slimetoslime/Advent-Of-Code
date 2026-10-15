#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <queue>
#include <unordered_map>
#include <vector>
#include <algorithm>

std::string getNextLine(std::string curr) {
    std::string next;
    for (int i{ 0 }; i < static_cast<int>(curr.length()); ++i) {
        std::size_t index{ static_cast<std::size_t>(i) };
        char left{ (i == 0) ? '.' : curr[index-1] }, 
            _{ curr[index] }, 
            right{ (i == static_cast<int>(curr.length())-1) ? '.' : curr[index+1] };

        switch (left) {
            case '.': 
            switch (right) {
                case '.': next += '.'; break;
                case '^': next += '^'; break;
            } 
            break;
            case '^':
            switch (right) {
                case '.': next += '^'; break;
                case '^': next += '.'; break;
            } 
            break;
        }
    }
    return next;
}

int getSafeTiles(const std::string& init, int nIterations) {
    int res{ static_cast<int>(std::ranges::count(init, '.')) };
    std::string curr{ init };
    for (int i{ 1 }; i < nIterations; ++i) {
        curr = getNextLine(curr);
        res += static_cast<int>(std::ranges::count(curr, '.'));
    }
    return res;
}

int main() {
    auto puzzle{ readLine("inputs/2016/day18") };

    int res{ getSafeTiles(puzzle, 40) };
    std::cout << "(Part 1) Total safe tiles: " << res << std::endl;

    int res2{ getSafeTiles(puzzle, 400000) };
    std::cout << "(Part 2) Total safe tiles with more rows: " << res2 << std::endl;
    return 0;
}
