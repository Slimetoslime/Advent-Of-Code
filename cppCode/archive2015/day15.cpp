#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <generator>
#include <algorithm>

struct Ingredient {
    std::vector<int> nutritions;
    int calories;
};

struct SumPerm {
    int length{-1};
    int sum{-1};

    std::generator<std::vector<int>> nextPermutation() {
        if (length == 1) {
            co_yield std::vector{sum}; 
        } else {
            for (int value{ 0 }; value <= sum; ++value) {
                SumPerm sp{length-1, sum-value};
                for (std::vector<int> perm: sp.nextPermutation()) {
                    std::vector<int> res{value};
                    res.append_range(perm);
                    co_yield res;
                }
            }
        }
    }
};

int getHighestScore(std::vector<Ingredient> available, int totalIngredients, int maxCalories) { // maxCalories = -1 to disable it
    SumPerm sp{static_cast<int>(available.size()), totalIngredients};

    int res{-1};
    for (std::vector<int> amounts: sp.nextPermutation()) {

        bool contEvaluation{ true };
        if (maxCalories > 0) {
            int totalCalories{ 0 };
            for (std::size_t i{ 0 }; i < amounts.size(); ++i) {
                totalCalories += amounts[i] * available[i].calories;
            }
            if (totalCalories != maxCalories) contEvaluation = false;
        }
        if (!contEvaluation) continue;

        std::vector<int> indivScore{0, 0, 0, 0};
        for (std::size_t i{ 0 }; i < amounts.size(); ++i) {
            for (std::size_t j{ 0 }; j < indivScore.size(); ++j) {
                indivScore[j] += amounts[i] * available[i].nutritions[j];
            }
        }

        int totalScore{1};
        for (int a: indivScore) {
            if (a < 0) continue;
            else totalScore *= a;
        }
        res = std::max(totalScore, res);
    }

    return res;
}

int main() {
    auto puzzle{readLines("inputs/2015/day15")};
    std::regex rgxPattern{ "\\w+: capacity (-?\\d+), durability (-?\\d+), flavor (-?\\d+), texture (-?\\d+), calories (-?\\d+)" };
    std::vector<Ingredient> available;

    for (std::string line: puzzle) {
        std::smatch result;
        if (std::regex_match(line, result, rgxPattern)) {
            std::vector<int> nutritionScore{std::stoi(result[1]), std::stoi(result[2]), std::stoi(result[3]), std::stoi(result[4])};
            Ingredient i{nutritionScore, std::stoi(result[5])};
            available.push_back(i);
        }
    }

    std::cout << "(Part 1) Highest score: " << getHighestScore(available, 100, -1) << std::endl;
    std::cout << "(Part 2) Highest score with calories: " << getHighestScore(available, 100, 500) << std::endl;
    
    return 0;
}
