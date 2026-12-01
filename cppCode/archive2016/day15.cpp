#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>

struct Disc {
    int initialPos;
    int numberOfPos;

    int posAfterTime(int);
};

int Disc::posAfterTime(int t) {
    return (initialPos + t) % numberOfPos;
}

struct DiscsList {
    int t{ 0 };
    std::vector<Disc> discs;

    int getCapsule(void);
};

int DiscsList::getCapsule() {
    while (true) {
        bool allPositionsEqual{ true };
        int firstDiscPosition{ discs[0].posAfterTime(t+1) };
        for (int i{ 1 }; i < static_cast<int>(discs.size()); ++i) {
            Disc disc{ discs[static_cast<std::size_t>(i)] };
            if (disc.posAfterTime(t+i+1) != firstDiscPosition) {
                allPositionsEqual = false;
                break;
            }
        }

        if (allPositionsEqual) return t;
        ++t;
    }
}

int main() {
    auto puzzle{ readLines("inputs/2016/day15") };
    std::regex linePattern{ R"(Disc #(?:\d+) has (\d+) positions; at time=0, it is at position (\d+).)" };

    DiscsList dl;
    for (const std::string& line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            Disc d{std::stoi(res[2]), std::stoi(res[1])};
            dl.discs.push_back(d);
        }
    }

    int resPartOne{ dl.getCapsule() };
    std::cout << "(Part 1) First time to press the button: " << resPartOne << std::endl;

    dl.t = 0;
    dl.discs.push_back(Disc{0, 11});

    int resPartTwo{ dl.getCapsule() };
    std::cout << "(Part 2) First time to press the button with new disc: " << resPartTwo << std::endl;

    return 0;
}
