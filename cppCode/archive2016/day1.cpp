#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <sstream>
#include <unordered_set>
#include <vector>
#include <algorithm>

enum CardinalDirection {North, South, East, West};

struct Position {
    CardinalDirection d{North};
    int x{0}, y{0};
    bool found{false};
    int x2{0}, y2{0};

    void getNewDirection(char);
    void moveForward(int);
    void moveIncrement(int);
    void printState(void);
    int getDistance(void);
    int getIncrementalDistance(void);

    bool operator==(const Position& other) const {
        return x2 == other.x2 && y2 == other.y2;
    }
};

namespace std {
    template<> struct hash<Position> {
        std::size_t operator()(const Position& p) const {
            std::size_t h1{ std::hash<int>{}(p.x2) };
            std::size_t h2{ std::hash<int>{}(p.y2) };

            return h1 ^ (h2 << 1);
        }
    };
}
std::unordered_set<Position> seen{Position{}};

void Position::getNewDirection(char lr) {
    switch (lr) {
        case 'L':
        switch (d) {
            case North: d = West; break;
            case West: d = South; break;
            case South: d = East; break;
            case East: d = North; break;
        }
        break;

        case 'R':
        switch (d) {
            case North: d = East; break;
            case East: d = South; break;
            case South: d = West; break;
            case West: d = North; break;
        }
        break;
    }
}
void Position::moveForward(int steps) {
    switch (d) {
        case North: y += steps; break;
        case South: y -= steps; break;
        case East: x += steps; break;
        case West: x -= steps; break;
    }
}
void Position::moveIncrement(int steps) {
    if (found) return;
    for (int i{ 0 }; i < steps; ++i) {
        switch (d) {
            case North: y2 += 1; break;
            case South: y2 -= 1; break;
            case East: x2 += 1; break;
            case West: x2 -= 1; break;
        }

        if (seen.contains(*this)) {
            found = true;
            std::cout << "(Part 2) Duplicate location distance: " << getIncrementalDistance() << std::endl; 
            return;
        }
        seen.insert(*this);
    }
}
void Position::printState() {
    std::cout << "(" << x << ", " << y << ") ";
    switch (d) {
        case North: std::cout << "Currently facing north"; break;
        case South: std::cout << "Currently facing south"; break;
        case East: std::cout << "Currently facing east"; break;
        case West: std::cout << "Currently facing west"; break;
    }
    std::cout << " [" << getDistance() << " away from (0, 0)]" << std::endl; 
}
int Position::getDistance() {
    return abs(x) + abs(y);
}
int Position::getIncrementalDistance() {
    return abs(x2) + abs(y2);
}

int main() {
    auto puzzle{readLine("inputs/2016/day1")};
    std::stringstream ss(puzzle);

    Position curr;
    for (std::string substr; std::getline(ss >> std::ws, substr, ',');) {
        curr.getNewDirection(substr[0]);
        curr.moveForward(std::stoi(substr.substr(1)));
        curr.moveIncrement(std::stoi(substr.substr(1)));
    }

    std::cout << "(Part 1) Distance away from (0, 0): " << curr.getDistance() << std::endl;

    return 0;
}
