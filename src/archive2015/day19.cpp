#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

int main() {
    auto puzzle{readLines("inputs/2015/day19")};
    std::string testString{ puzzle.back() };
    std::unordered_map<std::string, std::unordered_set<std::string>> replacementStrings;
    std::unordered_map<std::string, std::string> reverseReplace;

    std::regex linePattern{ "(\\w+) => (\\w+)"};
    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            if (replacementStrings.contains(res[1])) {
                replacementStrings[res[1]].insert(res[2]);
            } else {
                replacementStrings[res[1]] = {res[2]};
            }
            reverseReplace[res[2]] = res[1];
        }
    }

    for (const auto& [key, value]: reverseReplace) {
        std::cout << key << ": " << value << std::endl;
    }
    std::cout << reverseReplace.size() << std::endl;

    std::unordered_set<std::string> replacedStrings;
    for (const auto& [key, value]: replacementStrings) {
        std::size_t pos{ testString.find(key, 0) };
        while (pos != std::string::npos) {
            for (std::string sub: value) {
                std::string tempString{ testString };
                tempString.replace(pos, key.length(), sub); 
                replacedStrings.insert(tempString);
            }
            pos = testString.find(key, pos+1);
        }
    }

    int steps{ 0 };
    while (testString != "e") {
        for (const auto& [from, to]: reverseReplace) {
            std::size_t pos{ testString.find(from, 0) };
            if (pos != std::string::npos) {
                testString.replace(pos, from.length(), to);
                steps++;
            }
        }
    }

    std::cout << "(Part 1) Number of unique replaced strings: " << replacedStrings.size() << std::endl;
    std::cout << "(Part 2) Steps to get to the molecule: " << steps << std::endl;
    
    return 0;
}
