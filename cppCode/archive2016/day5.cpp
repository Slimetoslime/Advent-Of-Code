#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

// Slow af but whatever. This probably can be optimized with parallel computing.
int main() {
    auto puzzle{ "ojvtpuvg" };

    std::string res;
    std::string res2{ "________" };
    int i{ 0 };
    while (res2.contains("_")) {
        std::string hashed{ md5(puzzle + std::to_string(i)) };
        if (hashed.substr(0, 5) == "00000") {
            char toPlace{ hashed[5] };
            if ('0' <= toPlace && toPlace <= '7' && res2[static_cast<std::size_t>(toPlace - '0')] == '_') {
                res2[static_cast<std::size_t>(toPlace - '0')] = hashed[6];
                std::cout << res2 << std::endl;
            }
            res += toPlace;
        }
        i++;
    }

    std::cout << "(Part 1) Password: " << res.substr(0, 8) << std::endl;
    std::cout << "(Part 2) Updated password: " << res2.substr(0, 8) << std::endl;

    return 0;
}
