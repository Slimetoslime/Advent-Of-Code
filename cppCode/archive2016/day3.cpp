#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <queue>
#include <vector>
#include <algorithm>

struct Triangle {
    std::vector<int> sides{-1, -1, -1}; // Sorted vector from least to greatest

    bool checkValid(void);
};

bool Triangle::checkValid() {
    return (sides[0] + sides[1] > sides[2]);
}

std::vector<Triangle> transpose(const std::vector<Triangle>& triangles) {
    std::size_t n{ triangles.size() };
    std::vector<Triangle> transposedRes(n);

    for (std::size_t c{ 0 }; c < n; ++c) {
        for (std::size_t r{ 0 }; r < n; ++r) {
            transposedRes[r].sides[c] = triangles[c].sides[r];
        }
    }

    return transposedRes;
}

int main() {
    auto puzzle{readLines("inputs/2016/day3")};
    std::regex linePattern{ R"(\s+(\d+)\s+(\d+)\s+(\d+))" };

    std::vector<Triangle> threeTriangles;
    int validTriangles{ 0 };
    int validVerticalTriangles{ 0 };
    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            Triangle t{ {std::stoi(res[1]), std::stoi(res[2]), std::stoi(res[3])} };
            threeTriangles.push_back(t);
            std::sort(t.sides.begin(), t.sides.end());
            if (t.checkValid()) validTriangles++;
        }

        if (threeTriangles.size() == 3) {
            std::vector<Triangle> trans{ transpose(threeTriangles) };

            for (Triangle t: trans) {
                std::sort(t.sides.begin(), t.sides.end());
                if (t.checkValid()) validVerticalTriangles++;
            }

            threeTriangles.clear();
        }
    }

    std::cout << "(Part 1) Valid triangles: " << validTriangles << std::endl;
    std::cout << "(Part 2) Valid vertical triangles: " << validVerticalTriangles << std::endl;

    return 0;
}
