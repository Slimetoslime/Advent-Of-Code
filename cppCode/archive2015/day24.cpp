#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <algorithm>

using ull = unsigned long long;

int numberOfGroups{ 3 };
std::vector<int> numbers;
std::size_t n;
int targetWeight;

bool canBePartitioned(ull mask, int groupsLeft);

bool findGroup(ull remaining, int sum, int groupsLeft) {
    if (sum == targetWeight) return canBePartitioned(remaining, groupsLeft-1);
    if (sum > targetWeight) return false;

    for (std::size_t i{ 0 }; i < n; ++i) {
        ull bit{ 1ULL << i };
        if ((remaining & bit) == 0) continue;
        if (sum + numbers[i] > targetWeight) continue;
        if (findGroup(remaining ^ bit, sum + numbers[i], groupsLeft)) return true;
    }

    return false;
}

bool canBePartitioned(ull mask, int groupsLeft) {
    if (groupsLeft == 1) return true;
    return findGroup(mask, 0, groupsLeft);
}

ull bestQE{ ULLONG_MAX };
int bestCount{ INT_MAX };

void findFirstGroup(std::size_t start, int count, int sum, ull remaining, ull qe) {
    if (count > bestCount) return;
    if (sum == targetWeight) {
        if (canBePartitioned(remaining, numberOfGroups - 1)) {
            if (count < bestCount || (count == bestCount && qe < bestQE)) {
                bestCount = count;
                bestQE = qe;
            }
        }
        return;
    }

    if (sum > targetWeight) return;

    for (std::size_t i{ start }; i < n; ++i) {
        if (sum + numbers[i] > targetWeight) continue;
        findFirstGroup(i+1, count+1, sum + numbers[i], remaining ^ (1ULL << i), qe * static_cast<ull>(numbers[i]));
    }
}

int main() {
    auto puzzle{readLines("inputs/2015/day24")};

    int totalWeight{ 0 };
    for (std::string line: puzzle) {
        int x{ std::stoi(line) };
        numbers.push_back(x);
        totalWeight += x;
    }

    targetWeight = totalWeight / numberOfGroups;
    n = numbers.size();
    ull allPackages{ (1ULL << n) - 1 };
    findFirstGroup(0, 0, 0, allPackages, 1);

    std::cout << "(Part 1) Lowest Quantum Entanglement: " << bestQE << std::endl;

    numberOfGroups = 4;
    targetWeight = totalWeight / numberOfGroups;
    bestQE = ULLONG_MAX;
    bestCount = INT_MAX;
    findFirstGroup(0, 0, 0, allPackages, 1);

    std::cout << "(Part 2) Lowest Quantum Entanglement with 4 groups: " << bestQE << std::endl;
    
    return 0;
}
