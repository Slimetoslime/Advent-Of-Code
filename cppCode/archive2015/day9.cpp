#include "fileReader.h"
#include <iostream>
#include <string>
#include <string_view>
#include <regex>
#include <set>
#include <vector>
#include <unordered_map>
#include <algorithm>

using dist = unsigned int;

struct locationPair {
    std::string locationA;
    std::string locationB;

    bool operator==(const locationPair&) const = default;
};

struct locationPairHash {
    std::size_t operator()(const locationPair& p) const {
        auto h1{ std::hash<std::string>{}(p.locationA) };
        auto h2{ std::hash<std::string>{}(p.locationB) };

        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

int main() {
    auto puzzle{readLines("inputs/2015/day9.txt")};
    std::regex pathRegex{ "(\\w+) to (\\w+) = (\\d+)" };
    std::set<std::string> locations;
    std::unordered_map<locationPair, dist, locationPairHash> distanceMap;

    for (std::string line: puzzle) {
        std::smatch res;

        if (std::regex_match(line, res, pathRegex)) {
            locations.insert({res[1], res[2]});
            
            locationPair a{ res[1], res[2] };
            locationPair r{ res[2], res[1] };

            distanceMap[a] = static_cast<dist>(std::stoi(res[3]));
            distanceMap[r] = static_cast<dist>(std::stoi(res[3]));
        }
    }

    std::vector<std::string> locationPermutations(locations.begin(), locations.end());
    std::size_t n{ locationPermutations.size() };
    std::vector<dist> journeyDistances;

    do {
        if (locationPermutations[0] < locationPermutations[n-1]) {
            dist journeyDist{ 0 };
            for (std::size_t i{ 0 }; i < n-1; ++i) {
                locationPair p{ locationPermutations[i], locationPermutations[i+1] };
                journeyDist += distanceMap[p];
            }
            journeyDistances.push_back(journeyDist);
        }
    } while (std::next_permutation(locationPermutations.begin(), locationPermutations.end()));

    std::vector<dist>::iterator resMin{ std::min_element(journeyDistances.begin(), journeyDistances.end()) };
    std::vector<dist>::iterator resMax{ std::max_element(journeyDistances.begin(), journeyDistances.end()) };
    std::cout << "(Part 1) Shortest possible distance: " << *resMin << std::endl;
    std::cout << "(Part 2) Longest possible distance: " << *resMax << std::endl;
    
    return 0;
}
