#include "fileReader.h"
#include <iostream>
#include <string>
#include <string_view>


bool hasNVowels(std::string s, int n) {
    int count{ 0 };
    for (char& c: s) {
        if (std::string_view("aiueo").contains(c)) count++;
        if (count >= n) return true;
    }
    // std::cout << s << " has " << count << " vowel(s)!" << std::endl;
    return false;
}

bool hasDoubleLetters(std::string s) {
    for (std::string::size_type i{ 0 }; i < s.size()-1; ++i) {
        if (s[i] == s[i+1]) {
            // std::cout << s << " has double letters!" << std::endl;
            return true;
        }
    }

    // std::cout << s << " has no double letters!" << std::endl;
    return false;
}

bool hasSubstrings(std::string s, std::string (&ss)[4]) {
    for (const std::string& bannedS: ss) {
        if (s.contains(bannedS)) {
            // std::cout << bannedS << " was found in " << s << "!" << std::endl;
            return true;
        }
    }

    // std::cout << s << " has no matching substring!" << std::endl;
    return false;
}

bool hasDoublePairs(std::string s) {
    for (std::string::size_type i{ 0 }; i < s.size()-1; ++i) {
        std::string_view pair{ s.substr(i, 2) };
        std::string_view ss{ s.substr(i+2) };

        if (ss.contains(pair)) return true;
    }
    return false;
}

bool hasDoubleLetterSandwich(std::string s) {
    for (std::string::size_type i{ 0 }; i < s.size()-2; ++i) {
        if (s[i] == s[i+2]) return true;
    }
    return false;
}


int main() {
    auto puzzle{readLines("inputs/2015/day5.txt")};
    std::string banned[4]{ "ab", "cd", "pq", "xy" };

    int countPartOne{ 0 };
    int countPartTwo{ 0 };
    for (std::string s: puzzle) {
        if (hasNVowels(s, 3) && hasDoubleLetters(s) && !hasSubstrings(s, banned)) {
            countPartOne++;
        }
        if (hasDoublePairs(s) && hasDoubleLetterSandwich(s)) {
            countPartTwo++;
        }
    }

    std::cout << "(Part 1) Total nice strings: " << countPartOne << std::endl;
    std::cout << "(Part 2) Total updated nice strings: " << countPartTwo << std::endl;
    return 0;
}
