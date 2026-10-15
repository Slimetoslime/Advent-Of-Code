#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <vector>
#include <algorithm>

int sumFactors(int n) {
    if (n == 1) return 1;

    int res{ 1 };
    for (int i{ 2 }; i <= sqrt(n); ++i) {
        if (n % i == 0) {
            if (n / i == i) res += i;
            else res += (i + n/i);
        }
    }

    return res+n;
}

std::vector<int> sumFactorsSieve(int n) {
    std::vector<int> sieve(static_cast<std::size_t>(n), 0);

    for (int i{ 1 }; i < n; ++i) {
        for (int j{ 1 }; j <= 50; ++j) {
            std::size_t curr{static_cast<std::size_t>(i*j)};
            if (curr >= sieve.size()) break;
            sieve[curr] += i;
        }
    }

    return sieve;
}

int main() {
    int puzzle{29000000};

    for (int i{ 1 }; i < puzzle; i++) {
        if (sumFactors(i) * 10 >= puzzle) {
            std::cout << "(Part 1) Lowest house number to get the number of presents: " << i << std::endl;
            break;
        }
    }

    std::vector<int> sieve{sumFactorsSieve(puzzle)};

    int house{ 0 };
    for (int x: sieve) {
        if (x * 11 >= puzzle) {
            std::cout << "(Part 2) Lowest house number to get the number of presents: " << house << std::endl;
            break;
        }
        house++;
    }
    
    return 0;
}
