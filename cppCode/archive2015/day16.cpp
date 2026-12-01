#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <algorithm>

struct Aunt {
    int sueNumber{-1};
    std::vector<int> amounts{std::vector<int>(10, -1)};

    static std::size_t demultiplexProperty(const std::string&);
    bool compareToPossibleAunt(const Aunt&);
    bool compareToPossibleAuntWithUpdatedRules(const Aunt&);
};

std::size_t Aunt::demultiplexProperty(const std::string& property) {
    std::vector<std::string> possibleProperties{"children", "cats", "samoyeds", "pomeranians", "akitas", "vizslas", "goldfish", "trees", "cars", "perfumes"};
    for (std::size_t i{ 0 }; i < possibleProperties.size(); ++i) {
        if (possibleProperties[i] == property) return i;
    }
    throw std::logic_error("Property not found!");
}

bool Aunt::compareToPossibleAunt(const Aunt& other) {
    for (std::size_t i{ 0 }; i < this->amounts.size(); ++i) {
        if (other.amounts[i] == -1) continue;
        if (this->amounts[i] != other.amounts[i]) return false;
    }
    return true;
}

bool Aunt::compareToPossibleAuntWithUpdatedRules(const Aunt& other) {
    for (std::size_t i{ 0 }; i < this->amounts.size(); ++i) {
        if (other.amounts[i] == -1) continue;
        if (i == 1 || i == 7) {
            if (this->amounts[i] >= other.amounts[i]) return false;
        } else if (i == 3 || i == 6) {
            if (this->amounts[i] <= other.amounts[i]) return false;
        } else {
            if (this->amounts[i] != other.amounts[i]) return false;
        }
    }
    return true;
}

int main() {
    auto puzzle{readLines("inputs/2015/day16")};
    Aunt correctSue{-1, std::vector<int>{3, 7, 2, 3, 0, 0, 5, 3, 2, 1}};
    std::regex pattern{ "Sue (\\d+): (\\w+): (\\d+), (\\w+): (\\d+), (\\w+): (\\d+)" };

    std::vector<Aunt> setOfSues;
    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, pattern)) {
            Aunt a;
            a.sueNumber = std::stoi(res[1]);
            for (std::size_t i{ 2 }; i <= 6; i += 2) {
                a.amounts[Aunt::demultiplexProperty(res[i])] = std::stoi(res[i+1]);
            }
            setOfSues.push_back(a);
        }
    }

    for (Aunt a: setOfSues) {
        if (correctSue.compareToPossibleAunt(a)) {
            std::cout << "(Part 1) Most likely Sue: " << a.sueNumber << std::endl;
        }
        if (correctSue.compareToPossibleAuntWithUpdatedRules(a)) {
            std::cout << "(Part 2) Updated most likely Sue: " << a.sueNumber << std::endl;
        }
    }
    
    return 0;
}
