#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_set>
#include <vector>
#include <algorithm>

struct Passcode {
    std::vector<std::vector<char>> keypad;
    int x, y;

    void move(int, int);
    void moveSequence(const std::string&);
    char getChar(void);
};

void Passcode::move(int dx, int dy) {
    int nx{x + dx}, ny{y + dy};
    if (ny < 0 || ny >= static_cast<int>(keypad.size()) || nx < 0 || nx >= static_cast<int>(keypad[0].size())) return;
    if (keypad[static_cast<std::size_t>(ny)][static_cast<std::size_t>(nx)] == '\0') return;
    x = nx; y = ny;
}
void Passcode::moveSequence(const std::string& sequence) {
    for (char c: sequence) {
        switch (c) {
            case 'D': move(0, 1); break;
            case 'U': move(0, -1); break;
            case 'L': move(-1, 0); break;
            case 'R': move(1, 0); break;
        }
    }
}
char Passcode::getChar() {
    return keypad[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
}

int main() {
    auto puzzle{readLines("inputs/2016/day2")};

    std::vector<char> res, res2;
    Passcode part1{{
        {'1', '2', '3'}, 
        {'4', '5', '6'}, 
        {'7', '8', '9'}
    }, 1, 1},
        part2{{
            {'\0', '\0', '1', '\0', '\0'},
            {'\0', '2', '3', '4', '\0'},
            {'5', '6', '7', '8', '9'},
            {'\0', 'A', 'B', 'C', '\0'},
            {'\0', '\0', 'D', '\0', '\0'}
        }, 0, 2};
    for (std::string line: puzzle) {
        part1.moveSequence(line);
        res.push_back(part1.getChar());
        part2.moveSequence(line);
        res2.push_back(part2.getChar());
    }

    std::cout << "(Part 1) Bathroom passcode: ";
    for (char x: res) std::cout << x;
    std::cout << std::endl;

    std::cout << "(Part 2) Updated bathroom passcode: ";
    for (char x: res2) std::cout << x;
    std::cout << std::endl;

    return 0;
}
