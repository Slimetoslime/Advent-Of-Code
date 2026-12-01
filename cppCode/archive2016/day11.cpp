#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <algorithm>

struct GenChip {
    std::size_t generatorFloor{0};
    std::size_t microchipFloor{0};

    bool operator==(const GenChip& o) const {
        return (generatorFloor == o.generatorFloor) && (microchipFloor == o.microchipFloor);
    }
};

struct State {
    std::size_t elevator;
    std::vector<GenChip> placements;

    bool isWin(void);
    bool isValid(void);

    bool operator==(const State& o) const {
        return (elevator == o.elevator) && (placements == o.placements);
    }
};

bool State::isWin() {
    for (const GenChip& pair: placements) {
        if (pair.generatorFloor != 3 || pair.microchipFloor != 3) return false;
    }
    return true;
}

bool State::isValid() {
    for (std::size_t floor{ 0 }; floor < 4; ++floor) {
        bool hasGenerator{ false };
        for (const GenChip& pair: placements) {
            if (pair.generatorFloor == floor) {
                hasGenerator = true;
                break;
            }
        }
        if (!hasGenerator) continue;

        for (const GenChip& pair: placements) {
            if (pair.microchipFloor == floor && pair.generatorFloor != floor) return false;
        }
    }
    return true;
}

void canonicalize(State& s) {
    std::sort(s.placements.begin(), s.placements.end(),
    [](const GenChip& a, const GenChip& b) {
        return std::tie(a.generatorFloor, a.microchipFloor) < std::tie(b.generatorFloor, b.microchipFloor);
    });
}

struct StateHash {
    std::size_t operator()(const State& s) const {
        std::size_t h{ s.elevator };
        for (auto [gen, chip]: s.placements) {
            h = h * 31 + gen;
            h = h * 31 + chip;
        }
        return h;
    }
};

std::vector<int> getCurrentItems(const State& curr) {
    std::vector<int> res;
    for (std::size_t i{ 0 }; i < curr.placements.size(); ++i) {
        GenChip pair{ curr.placements[i] };
        if (pair.generatorFloor == curr.elevator) res.push_back(2*i);
        if (pair.microchipFloor == curr.elevator) res.push_back(2*i + 1);
    }
    return res;
}

void moveItem(State& curr, int item, int floor) {
    int i{ item / 2 };
    if (item % 2 == 0) curr.placements[i].generatorFloor = floor;
    else curr.placements[i].microchipFloor = floor;
}

std::vector<State> getNextStates(const State& curr) {
    std::vector<State> res;
    std::vector<int> items{ getCurrentItems(curr) };

    for (int direction: {-1, 1}) {
        if (curr.elevator == 0 && direction == -1) continue;
        std::size_t newFloor{ curr.elevator + static_cast<std::size_t>(direction) };
        if (newFloor >= 4) continue;

        for (std::size_t i{ 0 }; i < items.size(); ++i) {
            State next{ curr };
            moveItem(next, items[i], newFloor);
            next.elevator = newFloor;
            canonicalize(next);
            if (next.isValid()) res.push_back(next);
        }

        for (std::size_t i{ 0 }; i < items.size(); ++i) {
            for (std::size_t j{ i+1 }; j < items.size(); ++j) {
                State next{ curr };
                moveItem(next, items[i], newFloor);
                moveItem(next, items[j], newFloor);
                next.elevator = newFloor;
                canonicalize(next);
                if (next.isValid()) res.push_back(next);
            }
        }
    }

    return res;
}

int findMinimalMoves(State& initialState) {
    canonicalize(initialState);
    std::unordered_set<State, StateHash> seen;
    std::queue<std::pair<int, State>> toVisit;

    toVisit.push({0, initialState});
    int res{ INT_MAX };
    while (!toVisit.empty()) {
        auto [moves, curr]{ toVisit.front() }; toVisit.pop();

        if (seen.contains(curr)) continue;
        seen.insert(curr);
        if (curr.isWin()) {
            res = std::min(res, moves);
            continue;
        }

        std::vector<State> nextValidStates{ getNextStates(curr) };
        for (const State& next: nextValidStates) {
            toVisit.push({moves+1, next});
        }
    }

    return res;
}

const std::unordered_map<std::string, std::size_t> floorNames{
    {"first", 0}, {"second", 1}, {"third", 2}, {"fourth", 3}
};
int main() {
    auto puzzle{readLines("inputs/2016/day11")};
    std::regex floorPattern{ R"(The (\w+) floor contains ([^\r\n]*))" };
    std::regex itemPattern{ R"(a (\w+)(?:-compatible)? (microchip|generator))" };

    std::unordered_map<std::string, GenChip> materials;
    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, floorPattern)) {
            std::size_t floor{ floorNames.at(res[1]) };
            std::string contents{ res[2] };
            if (contents == "nothing relevant") continue;
            for (std::sregex_iterator it(contents.begin(), contents.end(), itemPattern), end; it != end; ++it) {
                std::smatch res2{ *it };

                std::string element{res2[1]}, type{res2[2]};
                if (type == "generator") materials[element].generatorFloor = floor;
                else materials[element].microchipFloor = floor;
            }
        }
    }

    std::vector<GenChip> initialPlacements;
    for (auto& [element, location]: materials) {
        initialPlacements.push_back(location);
        std::cout << element << ": {" << location.generatorFloor << ", " << location.microchipFloor << "}" << std::endl;
    }

    State initial{ 0, initialPlacements };
    std::cout << "(Part 1) Fewest steps to move everything to the fourth floor: " << findMinimalMoves(initial) << std::endl;

    initialPlacements.push_back(GenChip{0, 0});
    initialPlacements.push_back(GenChip{0, 0});
    State newInitial{ 0, initialPlacements };
    std::cout << "(Part 1) Fewest steps to move everything to the fourth floor with new pairs: " 
        << findMinimalMoves(newInitial) << std::endl;

    return 0;
}
