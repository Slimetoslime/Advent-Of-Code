#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_set>
#include <vector>
#include <algorithm>

std::vector<std::pair<unsigned long, unsigned long>> map;
bool isValid(unsigned long n) {
    for (auto [first, last]: map) {
        if (first <= n && n <= last) return false;
    }
    return true;
}

int getLowestAllowedIP() {
    for (auto [_, last]: map) {
        if (isValid(last+1)) return last+1;
    }
    return -1;
}

int getTotalAllowedIP() {
    unsigned long res{ 0 };
    for (auto [_, last]: map) {
        unsigned long curr{last+1};
        while (isValid(curr)) {
            ++res;
            ++curr;
        }
    }
    return res;
}

int main() {
    auto puzzle{ readLines("inputs/2016/day20") };
    std::regex linePattern{ R"((\d+)-(\d+))" };

    for (const std::string& line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            map.push_back({std::stoul(res[1]), std::stoul(res[2])});
        }
    }

    std::sort(map.begin(), map.end());
    std::cout << "(Part 1) Lowest valid IP: " << getLowestAllowedIP() << std::endl;
    std::cout << "(Part 2) Total valid IPs: " << getTotalAllowedIP() << std::endl;

    return 0;
}
