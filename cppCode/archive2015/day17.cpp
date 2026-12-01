#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <algorithm>

int getNumberOfCombinations(const std::vector<int>& numbers, std::size_t i, int currentTotal) {
    if (currentTotal == 0) return 1;
    if (currentTotal < 0 || i >= numbers.size()) return 0;

    int takes = getNumberOfCombinations(numbers, i+1, currentTotal - numbers[i]);
    int leaves = getNumberOfCombinations(numbers, i+1, currentTotal);

    return takes + leaves;
}

struct Result {
    int minimumContainers;
    int combinations;
};

Result getNumberOfCombinationsWithLeastContainers(const std::vector<int>& numbers, std::size_t i, int currentTotal) {
    if (currentTotal == 0) return {0, 1};
    if (currentTotal < 0 || i >= numbers.size()) return {INT_MAX, 0};

    Result takes = getNumberOfCombinationsWithLeastContainers(numbers, i+1, currentTotal - numbers[i]);
    Result leaves = getNumberOfCombinationsWithLeastContainers(numbers, i+1, currentTotal);

    if (takes.combinations > 0) takes.minimumContainers++;
    if (takes.minimumContainers < leaves.minimumContainers) return takes;
    if (takes.minimumContainers > leaves.minimumContainers) return leaves;

    if (takes.minimumContainers != INT_MAX) {
        return {takes.minimumContainers, takes.combinations + leaves.combinations};
    }

    return {INT_MAX, 0};
}

int main() {
    auto puzzle{readLines("inputs/2015/day17")};
    std::vector<int> numbers;

    for (std::string line: puzzle) {
        numbers.push_back(std::stoi(line));
    }
    
    std::cout << "(Part 1) Number of combinations: " << getNumberOfCombinations(numbers, 0, 150) << std::endl;
    std::cout << "(Part 2) Number of combinations with the least containers: " << getNumberOfCombinationsWithLeastContainers(numbers, 0, 150).combinations << std::endl;
    return 0;
}
