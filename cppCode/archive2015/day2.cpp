#include "fileReader.h"
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

int day2() {
    std::vector<std::string> puzzle{readLines("inputs/2015/day2.txt")};

    int totalRibbon{0};
    int totalWrappingPaper{0};
    for (std::string s: puzzle) {
        int w, l, h;
        std::stringstream ss(s);

        int i{0};
        std::string token;
        while (std::getline(ss, token, 'x')) {
            switch (i) {
                case 0: w = std::stoi(token); break;
                case 1: l = std::stoi(token); break;
                case 2: h = std::stoi(token); break;
            }
            i++;
        }

        totalWrappingPaper += 2*(w*l + w*h + l*h);
        int smallestArea{ std::min(w*l, std::min(l*h, w*h)) };
        totalWrappingPaper += smallestArea;

        int smallestPerimeter { std::min(w+l, std::min(l+h, w+h)) };
        totalRibbon += 2*smallestPerimeter;
        totalRibbon += w*l*h;
    }
    std::cout << "(Part 1) Total wrapping paper: " << totalWrappingPaper << std::endl;
    std::cout << "(Part 2) Total ribbon: " << totalRibbon << std::endl;

    return 0;
}
