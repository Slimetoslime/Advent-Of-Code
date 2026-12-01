#include "fileReader.h"
#include <iostream>
#include <string>
#include <string_view>
#include <regex>

int main() {
    auto puzzle{readLines("inputs/2015/day8.txt")};
    
    std::size_t count{ 0 };
    std::size_t count2{ 0 };
    for (std::string line: puzzle) {
        std::cout << line << std::endl;
        std::size_t codeRepLength{ line.size() };
        std::size_t inMemoryLength{ 0 };
        std::size_t reencodeLength{ 2 };
        
        // Skip opening and closing brackets
        for (std::size_t i{ 1 }; i < codeRepLength-1; ++i) {
            if (line[i] == '\\') {
                if (line[i+1] == 'x') { // Hexadecimal representation
                    i += 3;
                } else { // The double quotes or single backslash
                    i += 1;
                }
            }

            ++inMemoryLength;
        }

        for (std::size_t i{ 0 }; i < codeRepLength; ++i) {
            if (line[i] == '"' || line[i] == '\\') {
                reencodeLength += 2;
            } else {
                reencodeLength += 1;
            }
        }

        std::cout << codeRepLength << " - " << inMemoryLength << " = " << codeRepLength - inMemoryLength << std::endl;
        std::cout << reencodeLength << " - " << codeRepLength << " = " << reencodeLength - codeRepLength << std::endl;
        count += (codeRepLength - inMemoryLength);
        count2 += (reencodeLength - codeRepLength);
    }

    std::cout << "(Part 1) Difference between code representation and in memory: " << count << std::endl;
    std::cout << "(Part 2) Difference between reencoded and original code representation: " << count2 << std::endl;
    return 0;
}
