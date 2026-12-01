#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

int main() {
    auto puzzle{readLine("inputs/2016/day9")};
    std::regex parantheses{ R"(\((\d+)x(\d+)\))" };

    std::size_t i{ 0 };
    int res{ 0 };
    int repeats;
    std::size_t length;
    while (i < puzzle.size()) {
        if (puzzle[i] != '(') {
            ++res;
            ++i;
        } else {
            std::smatch searches;
            std::string substring{ puzzle.substr(i) }; 
            if (std::regex_search(substring, searches, parantheses)) {
                repeats = std::stoi(searches[2]);
                length = static_cast<std::size_t>(std::stoi(searches[1]));

                res += length * repeats;
                i += searches[0].length() + length;
            } else {
                ++i;
            }
        }
    }

    std::cout << "(Part 1) Length of decompressed string: " << res << std::endl;

    i = 0;
    unsigned long long res2{ 0 };
    std::vector<int> weights(puzzle.size(), 1);
    while (i < puzzle.size()) {
        if (puzzle[i] != '(') {
            res2 += weights[i];
            ++i;
        } else {
            std::smatch searches;
            std::string substring{ puzzle.substr(i) }; 
            if (std::regex_search(substring, searches, parantheses)) {
                repeats = std::stoi(searches[2]);
                length = static_cast<std::size_t>(std::stoi(searches[1]));

                i += searches[0].length();
                for (std::size_t j{ 0 }; j < length; ++j) {
                    weights[i+j] *= repeats;
                }
            } else {
                ++i;
            }
        }
    }

    std::cout << "(Part 2) Length of updated, decompressed string: " << res2 << std::endl;

    return 0;
}
