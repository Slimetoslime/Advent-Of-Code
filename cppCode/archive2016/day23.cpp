#include "fileReader.h"
#include "assembunny.h"
#include <iostream>
#include <string>
#include <regex>
#include <sstream>
#include <unordered_set>
#include <vector>
#include <algorithm>

int main() {
    auto puzzle{ readLines("inputs/2016/day23") };

    std::vector<Instruction> insList;
    for (std::string line: puzzle) {
        std::istringstream iss(line);
        std::string s;
        std::vector<std::string> res;
        while (std::getline(iss, s, ' ')) res.push_back(s);

        Instruction i;
        if (res[0] == "cpy") {
            i.ins = COPY;
            i.y = res[2][0];
            if (res[1][0] < 'a' || res[1][0] > 'd') i.val = std::stoi(res[1]); // ASCII Matching W
            else i.x = res[1][0];
        } else if (res[0] == "inc") {
            i.ins = INCREMENT;
            i.x = res[1][0];
        } else if (res[0] == "dec") {
            i.ins = DECREMENT;
            i.x = res[1][0];
        } else if (res[0] == "jnz") {
            i.ins = JUMP_NOT_ZERO;
            if (res[1][0] < 'a' || res[1][0] > 'd') i.val = std::stoi(res[1]);
            else i.x = res[1][0];
            if (res[2][0] < 'a' || res[2][0] > 'd') i.val2 = std::stoi(res[2]);
            else i.y = res[2][0];
        } else if (res[0] == "tgl") {
            i.ins = TOGGLE;
            if (res[1][0] < 'a' || res[1][0] > 'd') i.val = std::stoi(res[1]);
            else i.x = res[1][0];
        }
        else throw std::logic_error("Unknown instruction!");

        insList.push_back(i);
    }

    Processor p1{0, 
        {{'a', 7}, {'b', 0}, {'c', 0}, {'d', 0}},
        insList
    };
    p1.evaluateInstructions();
    std::cout << "(Part 1) Register 'a' after running: " << p1.registers['a'] << std::endl;

    Processor p2{0, 
        {{'a', 12}, {'b', 0}, {'c', 0}, {'d', 0}},
        insList
    };
    p2.evaluateInstructions();
    std::cout << "(Part 2) Register 'a' after running with updated initial value: " << p2.registers['a'] << std::endl;

    return 0;
}
