#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <unordered_map>
#include <set>
#include <algorithm>

class Reindeer {
    std::string name{"N/A"};
    int topSpeed{-1};
    int topDuration{-1};
    int restDuration{-1};

    int totalCycleTime{-1};

    public:
    Reindeer(const std::string&, int, int, int);
    int distanceAfterTime(int);
    std::string getName(void) {return name;};
};

Reindeer::Reindeer(const std::string& name, int topSpeed, int topDuration, int restDuration) {
    this->name = name;
    this->topSpeed = topSpeed;
    this->topDuration = topDuration;
    this->restDuration = restDuration;

    this->totalCycleTime = topDuration + restDuration;
}

int Reindeer::distanceAfterTime(int t) {
    int cycles{ t / totalCycleTime};
    int secondsLeftover{ t - (cycles * totalCycleTime)};

    int distance{ cycles * topSpeed * topDuration };
    if (secondsLeftover / topDuration >= 1) distance += topSpeed * topDuration;
    else distance += topSpeed * secondsLeftover;

    return distance;
}

template <class Key, class Value>
std::pair<Key, Value> findMaxValue(std::unordered_map<Key, Value> const &umap) {
    return *std::max_element(umap.begin(), umap.end(), []
            (const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                return a.second < b.second;
        });
}

int newScoring(std::vector<Reindeer> reindeers, int totalTime) {
    std::unordered_map<std::string, int> scores;
    for (Reindeer r: reindeers) {
        scores[r.getName()] = 0;
    }

    for (int t{ 1 }; t < totalTime+1; ++t) {
        std::unordered_map<std::string, int> curr{};
        for (Reindeer r: reindeers) {
            curr[r.getName()] = r.distanceAfterTime(t);
        }

        int maxValue{ findMaxValue(curr).second };
        for (std::pair<std::string, int> entry: curr) {
            if (entry.second == maxValue) scores[entry.first]++;
        }
    }

    return findMaxValue(scores).second;
}

int maxTime{2503};
int main() {
    auto puzzle{readLines("inputs/2015/day14")};
    std::regex lineFormat{ "(\\w+) can fly (\\d+) km\\/s for (\\d+) seconds, but then must rest for (\\d+) seconds."};
    std::vector<Reindeer> reindeers;

    for (const std::string& line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, lineFormat)) {
            Reindeer r{ res[1], std::stoi(res[2]), std::stoi(res[3]), std::stoi(res[4]) };
            reindeers.push_back(r);
        }
    }

    std::sort(reindeers.begin(), reindeers.end(), [](Reindeer a, Reindeer b) {
        return a.distanceAfterTime(maxTime) > b.distanceAfterTime(maxTime);
    });

    std::cout << "(Part 1) Furthest distance travelled: " << reindeers[0].distanceAfterTime(maxTime) << std::endl;
    std::cout << "(Part 2) Most points scored: " << newScoring(reindeers, maxTime) << std::endl;
    
    return 0;
}
