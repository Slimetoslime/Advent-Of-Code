#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>

struct personPair {
    std::string fromPerson;
    std::string toPerson;

    bool operator==(const personPair&) const = default;
};

struct personPairHash {
    std::size_t operator()(const personPair& p) const {
        auto h1{ std::hash<std::string>{}(p.fromPerson) };
        auto h2{ std::hash<std::string>{}(p.toPerson) };

        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

int getOptimalHappiness(std::set<std::string> peopleSet, std::unordered_map<personPair, int, personPairHash> happinessMap) {
    std::vector<std::string> peoplePermutation(peopleSet.begin(), peopleSet.end());
    std::size_t n{peopleSet.size()};
    std::vector<int> totalHappiness;

    do {
        int sum{0};
        for (std::size_t i{0}; i < n; ++i) {
            personPair curr{ peoplePermutation[i], peoplePermutation[(i+1) % n] };
            personPair rCurr{ peoplePermutation[(i+1) % n], peoplePermutation[i] };
            sum += happinessMap[curr] + happinessMap[rCurr];
        }
        totalHappiness.push_back(sum);
    } while (std::next_permutation(peoplePermutation.begin(), peoplePermutation.end()));

    std::vector<int>::iterator resMax{ std::max_element(totalHappiness.begin(), totalHappiness.end()) };
    return *resMax;
}

int main() {
    auto puzzle{readLines("inputs/2015/day13")};
    std::regex lineTemplate{ "(\\w+) would (gain|lose) (\\d+) happiness units by sitting next to (\\w+)." };
    std::set<std::string> peopleSet;
    std::unordered_map<personPair, int, personPairHash> happinessMap;

    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, lineTemplate)) {
            peopleSet.insert(res[1]);
            peopleSet.insert(res[4]);
            personPair p{ res[1], res[4] };

            if (res[2] == "gain") {
                happinessMap[p] = std::stoi(res[3]);
            } else if (res[2] == "lose") {
                happinessMap[p] = -1 * std::stoi(res[3]);
            } else {
                throw std::logic_error("Unknown command!");
            }
        }
    }

    std::cout << "(Part 1) Maximum happiness levels: " << getOptimalHappiness(peopleSet, happinessMap) << std::endl;

    peopleSet.insert("Me");
    for (const std::string& person: peopleSet) {
        personPair mePair{ person, "Me" };
        personPair rMePair{ "Me", person };
        happinessMap[mePair] = 0;
        happinessMap[rMePair] = 0;
    }

    std::cout << "(Part 2) Maximum happiness levels with me: " << getOptimalHappiness(peopleSet, happinessMap) << std::endl;
    
    return 0;
}
