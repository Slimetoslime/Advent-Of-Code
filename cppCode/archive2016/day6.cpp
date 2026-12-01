#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

int main() {
    auto puzzle{ readLines("inputs/2016/day6") };

    std::string res;
    std::string leastRes;
    for (std::size_t i{ 0 }; i < puzzle[0].length(); ++i) {
        std::unordered_map<char, int> counter;
        for (std::string line: puzzle) {
            counter[line[i]]++;
        }
        res += std::max_element(counter.begin(), counter.end(), [](const std::pair<char, int> p1, const std::pair<char, int> p2) {
                    return p1.second < p2.second;
                })->first;
        leastRes += std::max_element(counter.begin(), counter.end(), [](const std::pair<char, int> p1, const std::pair<char, int> p2) {
                    return p1.second > p2.second;
                })->first;
    }

    std::cout << "(Part 1) Message: " << res << std::endl;
    std::cout << "(Part 2) Updated message: " << leastRes << std::endl;

    return 0;
}
