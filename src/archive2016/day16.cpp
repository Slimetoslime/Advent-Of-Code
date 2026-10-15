#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <algorithm>

std::string populate(const std::string& a) {
    std::string b;

    for (int i{ static_cast<int>(a.size())-1 }; i > -1; --i) {
        char c{ a[static_cast<std::size_t>(i)] };
        switch (c) {
            case '0': b += '1'; break;
            case '1': b += '0'; break;
            default: throw std::logic_error("Unknown character!");
        }
    }

    return a + '0' + b;
}

std::string checksumDivision(const std::string& s) {
    std::string res;
    for (std::size_t i{ 0 }; i < s.length(); i += 2) {
        if (s[i] == s[i+1]) res += '1';
        else res += '0';
    }
    return res;
}

std::string getChecksum(const std::string& s) {
    std::string res{ checksumDivision(s) };
    while (res.length() % 2 == 0) {
        res = checksumDivision(res);
    }
    return res;
}

std::string getChecksum(const std::string& s, std::size_t minLength) {
    std::string part{ s };
    while (part.length() < minLength) {
        part = populate(part);
    }
    part = part.substr(0, minLength);
    return getChecksum(part);
}

int main() {
    auto puzzle{ readLine("inputs/2016/day16") };

    std::cout << "(Part 1) Checksum: " << getChecksum(puzzle, 272) << std::endl;
    std::cout << "(Part 2) Checksum with more capacity: " << getChecksum(puzzle, 35651584) << std::endl;

    return 0;
}
