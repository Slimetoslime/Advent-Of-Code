#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

int main() {
    auto puzzle{ readLines("inputs/2016/day7") };
    std::regex goodPalindromes{ R"((\w)(\w)\2\1)" };
    std::regex badPalindromes{ R"(\[[^\]]*(\w)(\w)\2\1[^\]]*\])" }; 

    int goodTLS{ 0 };
    for (const std::string& line: puzzle) {
        if (std::regex_search(line, badPalindromes)) continue;

        for (std::sregex_iterator it(line.begin(), line.end(), goodPalindromes), end; it != end; ++it) {
            const std::smatch& res{ *it };

            if (res[1] == res[2]) continue;
            goodTLS++;
            break;
        }
    }

    int goodSSL{ 0 };
    std::regex aba{ R"((\w)(\w)\1)" };
    std::regex outside{ R"((^|\])[^[]*)" };
    for (const std::string& line: puzzle) {
        bool found{ false };
        for (std::sregex_iterator it(line.begin(), line.end(), outside), end; it != end; ++it) {
            std::string outString{ it->str() };

            for (std::size_t i{ 0 }; i < outString.size(); ++i) {
                std::smatch inRes;
                if (!std::regex_search(
                    outString.cbegin() + static_cast<std::string::difference_type>(i), 
                    outString.cend(), inRes, aba) || inRes.position() != 0) 
                continue;

                if (inRes[1] == inRes[2]) continue;

                std::string babString { R"(\[[^\]]*)" };
                babString += inRes[2];
                babString += inRes[1];
                babString += inRes[2];
                babString += R"([^\]]*\])";
                std::regex bab{ babString };

                if (std::regex_search(line, bab)) {
                    found = true;
                    break;
                }
            }
            if (found) {goodSSL++; break;}
        }
    }

    std::cout << "(Part 1) Number of TLS-compliant addresses: " << goodTLS << std::endl;
    std::cout << "(Part 2) Number of SSL-compliant addresses: " << goodSSL << std::endl;

    return 0;
}
