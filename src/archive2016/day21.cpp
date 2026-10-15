#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_set>
#include <vector>
#include <algorithm>

using index = std::size_t;

struct String {
    std::string toTransform;

    void swap(index, index);
    void swap(char, char);
    void rotate(bool, index);
    void rotate(char);
    void reverseRotate(char);
    void reverse(index, index);
    void move(index, index);
};

void String::swap(index x, index y) {
    std::swap(toTransform[x], toTransform[y]);
}

void String::swap(char x, char y) {
    std::swap(toTransform[toTransform.find(x)], toTransform[toTransform.find(y)]);
}

void String::rotate(bool isRight, index x) {
    x %= toTransform.size();
    if (isRight) std::rotate(toTransform.begin(), toTransform.end() - x, toTransform.end());
    else std::rotate(toTransform.begin(), toTransform.begin() + x, toTransform.end());
}

void String::rotate(char x) {
    index rotateValue{ 1 + toTransform.find(x) };
    rotateValue += (toTransform.find(x) >= 4) ? 1ULL : 0ULL;
    String::rotate(true, rotateValue);
}

void String::reverseRotate(char x) {
    for (index i{ 0 }; i < toTransform.size(); ++i) {
        String candidate{toTransform};
        candidate.rotate(false, i);
        candidate.rotate(x);

        if (candidate.toTransform == toTransform) {
            rotate(false, i);
            return;
        }
    }
}

void String::reverse(index x, index y) {
    std::reverse(toTransform.begin() + x, toTransform.begin() + y + 1);
}

void String::move(index x, index y) {
    char c = toTransform[x];
    toTransform.erase(x, 1);
    toTransform.insert(y, 1, c);
}

int main() {
    auto puzzle{ readLines("inputs/2016/day21") };
    std::regex swap{ R"(swap (position|letter) (.+) with \1 (.+))" };
    std::regex rotate{ R"(rotate (left|right) (\d+) steps?)" };
    std::regex rotateBased{ R"(rotate based on position of letter (\w+))" };
    std::regex reverse{ R"(reverse positions (\d+) through (\d+))" };
    std::regex move{ R"(move position (\d+) to position (\d+))" };

    String s{ "abcdefgh" };
    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, swap)) {
            if (res[1] == "position") s.swap(std::stoull(res[2]), std::stoull(res[3]));
            else s.swap(res.str(2)[0], res.str(3)[0]);
        } else if (std::regex_match(line, res, rotate)) {
            if (res[1] == "left") s.rotate(false, std::stoull(res[2]));
            else s.rotate(true, std::stoull(res[2]));
        } else if (std::regex_match(line, res, rotateBased)) {
            s.rotate(res.str(1)[0]);
        } else if (std::regex_match(line, res, reverse)) {
            s.reverse(std::stoull(res[1]), std::stoull(res[2]));
        } else if (std::regex_match(line, res, move)) {
            s.move(std::stoull(res[1]), std::stoull(res[2]));
        } else throw std::logic_error("Unknown instruction!");
    }

    std::cout << "(Part 1) Transformed string: " << s.toTransform << std::endl;

    String s2{ "fbgdceah" };
    for (int i{ static_cast<int>(puzzle.size())-1 }; i > -1; --i) {
        std::string line{ puzzle[static_cast<std::size_t>(i)] };
        std::smatch res;
        if (std::regex_match(line, res, swap)) {
            if (res[1] == "position") s2.swap(std::stoull(res[2]), std::stoull(res[3]));
            else s2.swap(res.str(2)[0], res.str(3)[0]);
        } else if (std::regex_match(line, res, rotate)) {
            if (res[1] == "left") s2.rotate(true, std::stoull(res[2]));
            else s2.rotate(false, std::stoull(res[2]));
        } else if (std::regex_match(line, res, rotateBased)) {
            s2.reverseRotate(res.str(1)[0]);
        } else if (std::regex_match(line, res, reverse)) {
            s2.reverse(std::stoull(res[1]), std::stoull(res[2]));
        } else if (std::regex_match(line, res, move)) {
            s2.move(std::stoull(res[2]), std::stoull(res[1]));
        } else throw std::logic_error("Unknown instruction!");
    }

    std::cout << "(Part 2) Untransformed string: " << s2.toTransform << std::endl;

    return 0;
}
