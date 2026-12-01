#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <omp.h>
#include <atomic>

int size{ 25000 };
std::string puzzle{ readLine("inputs/2016/day14") };
std::vector<std::string> generatedHashes(size);
std::vector<std::string> generatedHashes2(size);
std::unordered_map<char, std::unordered_set<int>> info{};
std::unordered_map<char, std::unordered_set<int>> info2{};
// Each entry of the map is (character that has a quintuplet, list of indices that it appeared in)

char findNplet(const std::string& hash, size_t n) {
    if (n == 0) return '\0';

    for (size_t i = 0; i + n <= hash.size(); ++i) {
        bool match = true;

        for (size_t j = 1; j < n; ++j) {
            if (hash[i] != hash[i + j]) {
                match = false;
                break;
            }
        }

        if (match) {
            return hash[i];
        }
    }

    return '\0';
}

std::string generateHash(int index, bool part2) {
    std::string toHash{ puzzle + std::to_string(index) };
    toHash = md5(toHash);

    if (part2) {
        for (int i{ 0 }; i < 2016; ++i) {
            toHash = md5(toHash);
        }
    }
    
    char c{ findNplet(toHash, 5) };
    if (c != '\0') {
        #pragma omp critical
        {if (part2) info2[c].insert(index);
        else info[c].insert(index);}
    }
    return toHash;
}

bool isKey(int index, char c, bool part2) {
    const auto& map = part2 ? info2 : info;

    if (!map.contains(c)) return false;

    for (int testIndex: map.at(c)) {
        if (testIndex > index && testIndex <= index + 1000) {
            return true;
        }
    }

    return false;
}

void generateHashes() {
    std::cout << "Generating hashes!" << std::endl;

    std::atomic<int> completed{0};

    #pragma omp parallel for
    for (int i = 0; i < size; ++i) {
        generatedHashes[i] = generateHash(i, false);
        generatedHashes2[i] = generateHash(i, true);

        int count = ++completed;

        if (count % 1000 == 0) {
            std::cout << "Progress: "
                    << count
                    << "/" << size << " ("
                    << (100.0 * count / size)
                    << "%)\n";
        }
    }
    std::cout << "Hashes have been generated!" << std::endl;
}

int findFinalKey(int limit, bool part2) {
    if (part2) std::cout << "Part 2 mode is on!" << std::endl;
    else std::cout << "Part 1 mode is on!" << std::endl;

    int i{ 0 };
    int validKeyCount{ 0 };
    while (validKeyCount < limit) {
        char c{ (part2) ? findNplet(generatedHashes2[i], 3) : findNplet(generatedHashes[i], 3) };
        if (c != '\0') {
            if (isKey(i, c, part2)) {
                validKeyCount++;
            }
        }
        ++i;
    }

    return i-1;
}

// This is horrendously slow but I don't want to write an MD5 hashing algorithm so deal with it
int main() {
    generateHashes();

    int res{ findFinalKey(64, false) };
    std::cout << "(Part 1) 64th valid index: " << res << std::endl;

    int res2{ findFinalKey(64, true) };
    std::cout << "(Part 2) 64th valid index with key stretching: " << res2 << std::endl;

    return 0;
}
