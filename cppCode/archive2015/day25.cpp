#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <algorithm>

using ull = unsigned long long;

int flattenIndex(int row, int column) {
    int rowColumnSum{ row + column };
    int sig{ ((rowColumnSum-2) * (rowColumnSum-1)) / 2};
    return sig + column - 1;
}

ull getCode(int row, int column) {
    int iterateTimes{ flattenIndex(row, column) };

    ull n{ 20151125 };
    for (int i{ 0 }; i < iterateTimes; ++i) {
        n *= 252533;
        n %= 33554393;
    }

    return n;
}

int main() {
    auto puzzle{readLines("inputs/2015/day25")};
    int r, c;

    std::regex pattern{ "To continue, please consult the code grid in the manual.  Enter the code at row (\\d+), column (\\d+)." };
    std::smatch res;
    if (std::regex_match(puzzle[0], res, pattern)) {
        r = std::stoi(res[1]);
        c = std::stoi(res[2]);
    }
    
    std::cout << "(Part 1) Code to input: "<< getCode(r, c) << std::endl;

    return 0;
}
