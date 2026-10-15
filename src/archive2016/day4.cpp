#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

struct Room {
    std::string name, checksum;
    int id;

    std::string expectedChecksum(void);
    bool isReal(void);
    void printShifted(void);
};

std::string Room::expectedChecksum() {
    std::unordered_map<char, int> counts;

    for (const char& c: name) {
        if (c == '-') continue;
        counts[c]++;
    }

    std::vector<std::pair<char, int>> entries(counts.begin(), counts.end());
    std::sort(entries.begin(), entries.end(), [](const auto& lhs, const auto& rhs) {
        if (lhs.second != rhs.second) {
            return lhs.second > rhs.second;
        }

        return lhs.first < rhs.first;
    });

    std::string res;
    for (std::size_t i{ 0 }; i < 5; ++i) {
        res += entries[i].first;
    }
    return res;
}

bool Room::isReal() {
    std::string expected{ expectedChecksum() };
    if (checksum != expected) return false;

    return true;
}

void Room::printShifted() {
    std::string res;

    int shift{ id % 26 };
    for (const char& c: name) {
        if (c == '-') res += ' ';
        else res += char(int(c + shift - 'a') % 26 + 'a');
    }

    std::cout << "Decrypted name: " << res << " (" << id << ")" << std::endl;
}

int main() {
    auto puzzle{readLines("inputs/2016/day4")};
    std::regex linePattern{ R"((.+)-(\d+)\[(\w{5})\])" };

    int total{ 0 };
    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            Room r{ res[1], res[3], std::stoi(res[2]) };
            if (r.isReal()) {
                total += r.id;
                r.printShifted();
            }
        }
    }

    std::cout << "(Part 1) ID Sum of real rooms: " << total << std::endl;

    return 0;
}
