#include "fileReader.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <numeric>
#include <algorithm>

int main() {
    auto puzzle{readLine("inputs/2015/day12")};
    std::vector<int> numbersFound;

    for (std::size_t i{ 0 }; i < puzzle.length(); ++i) {
        if (std::isdigit(puzzle[i]) ||
            (puzzle[i] == '-' && i+1 < puzzle.length() && std::isdigit(puzzle[i+1]))) {
                std::size_t start{ i };
                if (puzzle[i] == '-') ++i;
                while (i+1 < puzzle.length() && std::isdigit(puzzle[i+1])) {
                    ++i;
                }
                int num{ std::stoi(puzzle.substr(start, i-start+1)) };
                numbersFound.push_back(num);
            }
    }

    int sum{ std::accumulate(numbersFound.begin(), numbersFound.end(), 0 )};
    std::cout << "(Part 1) Sum of numbers: " << sum << std::endl; 

    // I'm not looking forward to write my own json parser for this, sorry!
    return 0;
}
