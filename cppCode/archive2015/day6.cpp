#include "fileReader.h"
#include <iostream>
#include <string>
#include <string_view>
#include <regex>

void turnOn(bool (&bArray)[1000][1000], unsigned int (&iArray)[1000][1000], int left, int top, int right, int bottom) {
    for (int i{top}; i <= bottom; ++i) {
        for (int j{left}; j <= right; ++j) {
            bArray[i][j] = true;
            iArray[i][j]++;
        }
    }
}

void turnOff(bool (&bArray)[1000][1000], unsigned int (&iArray)[1000][1000], int left, int top, int right, int bottom) {
    for (int i{top}; i <= bottom; ++i) {
        for (int j{left}; j <= right; ++j) {
            bArray[i][j] = false;
            if (iArray[i][j] != 0) iArray[i][j]--;
        }
    }
}

void toggle(bool (&bArray)[1000][1000], unsigned int (&iArray)[1000][1000], int left, int top, int right, int bottom) {
    for (int i{top}; i <= bottom; ++i) {
        for (int j{left}; j <= right; ++j) {
            bArray[i][j] = !bArray[i][j];
            iArray[i][j] += 2;
        }
    }
}

int main() {
    auto puzzle{readLines("inputs/2015/day6.txt")};
    static bool lightsArray[1000][1000]{ {false} };
    static unsigned int brightnessArray[1000][1000]{ {0} };
    std::regex rgx{ ".+ (\\d+),(\\d+) through (\\d+),(\\d+)" };

    for (std::string s: puzzle) {
        std::smatch m;
        std::regex_match(s, m, rgx);

        if (s.starts_with("turn on")) {
            std::cout << "Turning on!" << std::endl;
            turnOn(lightsArray, brightnessArray, std::stoi(m[1]), std::stoi(m[2]), std::stoi(m[3]), std::stoi(m[4]));
        } else if (s.starts_with("turn off")) {
            std::cout << "Turning off!" << std::endl;
            turnOff(lightsArray, brightnessArray, std::stoi(m[1]), std::stoi(m[2]), std::stoi(m[3]), std::stoi(m[4]));
        } else if (s.starts_with("toggle")) {
            std::cout << "Toggling!" << std::endl;
            toggle(lightsArray, brightnessArray, std::stoi(m[1]), std::stoi(m[2]), std::stoi(m[3]), std::stoi(m[4]));
        } else {
            throw std::logic_error("Foreign command detected!");
        }
    }

    int countOne{0};
    unsigned long long countTwo{0};
    for (int i{0}; i <= 999; ++i) {
        for (int j{0}; j <= 999; ++j) {
            if (lightsArray[i][j]) countOne++;
            countTwo += brightnessArray[i][j];
        }
    }
    
    std::cout << "(Part 1) Total lights on: " << countOne << std::endl;
    std::cout << "(Part 2) Total brightness: " << countTwo << std::endl;
    return 0;
}
