#include "fileReader.h"
#include <iostream>
#include <string>
#include <vector>

int day1() {
    std::string puzzle{readLine("inputs/2015/day1.txt")};

    std::size_t firstToBasement{0};
    int currFloor{0};
    for (std::size_t i{0}; i < puzzle.size(); ++i) {
        char c{puzzle[i]};
        if (c == '(') currFloor++;
        else currFloor--;

        if (currFloor < 0 && firstToBasement == 0) firstToBasement = i+1;
    }
    std::cout << "Final floor: " << currFloor << std::endl;
    std::cout << "First position to go negative: " << firstToBasement << std::endl;

    return 0;
}
