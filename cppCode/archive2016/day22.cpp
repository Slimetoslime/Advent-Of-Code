#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_set>
#include <vector>
#include <algorithm>

struct Node {
    friend std::ostream& operator<<(std::ostream&, const Node&);
    int x, y;
    int used, available;

    bool isEmpty(void);
    bool canFit(const Node&);
    bool operator==(const Node& o) const {
        return x == o.x && y == o.y;
    }
    bool isValid(const Node&);
};

std::ostream& operator<<(std::ostream& outs, const Node& vs) {
    return outs << "(" << vs.x << ", " << vs.y << ") Used: " << vs.used << "T, Available: " << vs.available << "T.";
}

bool Node::isEmpty() {
    return used == 0;
}

bool Node::canFit(const Node& o) {
    return o.available >= used;
}

bool Node::isValid(const Node& o) {
    if (isEmpty()) return false;
    if (*this == o) return false;
    return canFit(o);
}

int main() {
    auto puzzle{ readLines("inputs/2016/day22") };
    std::regex linePattern{ R"(\/dev\/grid\/node-x(\d+)-y(\d+)\s+\d+T\s+(\d+)T\s+(\d+)T\s+\d+%)" };

    int rows{-1}, cols{-1};
    std::vector<Node> nodes;
    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            int r{ std::stoi(res[1]) }, c{ std::stoi(res[2]) };
            Node n{ r, c, std::stoi(res[3]), std::stoi(res[4]) };
            rows = std::max(rows, r);
            cols = std::max(cols, c);
            nodes.push_back(n);
        }
    }
    rows++; cols++;
    std::cout << rows << " " << cols << std::endl;

    int valids{ 0 };
    for (Node n0: nodes) {
        if (n0.isEmpty()) continue;
        for (Node n1: nodes) {
            if (n0.isValid(n1)) {
                valids++;
            }
        }
    }

    std::cout << "(Part 1) List of valid pairs: " << valids << std::endl;

    // Pretty print grid
    std::size_t i{ 0 };

    for (int r{ 0 }; r < rows; ++r) {
        for (int c{ 0 }; c < cols; ++c) {

            if (c == 0) {
                if (r == 0) {
                    std::cout << "N";
                } else if (r == rows - 1) {
                    std::cout << "G";
                } else {
                    std::cout << ".";
                }
            } else {
                Node curr{ nodes[i] };

                if (curr.used == 0) {
                    std::cout << "F";
                } else if (curr.used > 100) {
                    std::cout << "#";
                } else {
                    std::cout << ".";
                }
            }

            ++i;
        }

        std::cout << '\n';
    }

    return 0;
}
