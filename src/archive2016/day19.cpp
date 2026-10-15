#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

int josephus(int n, int k) {
    int i{ 1 }, res{ 0 };
    while (i <= n) {
        res = (res + k) % i;
        ++i;
    }
    return res+1;
}

int floorLog3(int n) {
    int i{ 0 };
    int threeToI{ 1 };
    while (threeToI*3 <= n) {
        threeToI *= 3;
        ++i;
    }
    return i;
}

int modifiedJosephus(int n) {
    int p{ static_cast<int>(pow(3, floorLog3(n))) };
    return ((n == p) ? (n) : (n-p)) + std::max(0, n-2*p);
}

int main() {
    auto puzzle{ readLine("inputs/2016/day19") };

    std::cout << "(Part 1) Last elf standing: " << josephus(std::stoi(puzzle), 2) << std::endl;
    std::cout << "(Part 2) Last elf standing with updated rules: " << modifiedJosephus(std::stoi(puzzle)) << std::endl;

    return 0;
}
