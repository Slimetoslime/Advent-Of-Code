#include "fileReader.h"
#include <iostream>
#include <string>
#include <string_view>
#include <regex>
#include <vector>
#include <unordered_set>
#include <algorithm>

class Password {
    std::vector<int> letters{};
    bool isIncreasing(void);
    bool containsBannedLetters(void);
    bool containsTwoDoubleLetters(void);

    public:
    Password(const std::string&);
    void increment(void);
    bool isValid(void);
    void printPassword(void);
    std::string getPassword(void);
    std::string getNextPassword(void);
};

bool Password::isIncreasing() {
    for (std::size_t i{ 2 }; i < letters.size(); ++i) {
        if (letters[i] == letters[i-1] + 1 && letters[i] == letters[i-2] + 2) {
            return true;
        }
    }
    return false;
}
bool Password::containsBannedLetters() {
    std::unordered_set<int> bannedLetters{ 9, 15, 12 };
    for (std::size_t i{ 0 }; i < letters.size(); ++i) {
        if (bannedLetters.contains(letters[i])) return true;
    }
    return false;
}
bool Password::containsTwoDoubleLetters() {
    int count{ 0 };
    for (std::size_t i{ 1 }; i < letters.size(); ++i) {
        if (letters[i] == letters[i-1]) {
            ++i;
            count++;
        }
        if (count == 2) return true;
    }
    return false;
}

Password::Password(const std::string& password) {
    for (char c: password) {
        int letterValue{ c - 96 };
        letters.push_back(letterValue);
    }
}
void Password::increment() {
    for (auto it{ letters.rbegin() }; it != letters.rend(); ++it) {
        if (*it < 26) {
            ++(*it);
            return;
        }
        *it = 1;
    }
    letters.insert(letters.begin(), 1);
}
bool Password::isValid() {
    if (isIncreasing() && containsTwoDoubleLetters() && !containsBannedLetters()) return true;
    return false;
}
void Password::printPassword() {
    std::cout << getPassword() << std::endl;
}
std::string Password::getPassword() {
    std::string res;
    for (int i: letters) {
        res.push_back(static_cast<char>(i + 96));
    }
    return res;
}
std::string Password::getNextPassword() {
    while (true) {
        increment();
        if (isValid()) return getPassword();
    }
}

int main() {
    auto puzzle{"cqjxjnds"};

    Password p{puzzle};
    
    std::cout << "(Part 1) Next valid password: " << p.getNextPassword() << std::endl;
    std::cout << "(Part 2) Valid password after: " << p.getNextPassword() << std::endl;
    return 0;
}
