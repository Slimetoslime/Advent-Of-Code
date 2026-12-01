#include "fileReader.h"
#include <iostream>
#include <string>
#include <string_view>
#include <regex>
#include <set>
#include <vector>
#include <unordered_map>
#include <algorithm>

std::string countAndSay(const std::string& preset, int nthTerm) {
    std::string curr{ preset };

    for (int i{ 2 }; i <= nthTerm+1; ++i) {
        std::string next{""};
        int count{ 1 };

        for (std::size_t j{ 1 }; j < curr.length(); ++j) {
            if (curr[j] == curr[j-1]) count++;
            else {
                next += std::to_string(count) + curr[j-1];
                count = 1;
            }
        }

        next += std::to_string(count) + curr.back();
        curr = next;
    }

    return curr;
}

int main() {
    auto puzzle{"1321131112"};

    std::cout << "(Part 1) After 40 iterations: " << countAndSay(puzzle, 40).length() << std::endl;
    std::cout << "(Part 2) After 50 iterations: " << countAndSay(puzzle, 50).length() << std::endl;
    
    return 0;
}
