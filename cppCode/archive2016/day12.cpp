#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <queue>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <algorithm>

enum InstructionType {COPY, INCREMENT, DECREMENT, JUMP_NOT_ZERO};
struct Instruction {
    InstructionType ins;
    char x{'\0'}, y{'\0'};
    int val{0}, val2{0};
};

struct Processor {
    int index{0};
    std::unordered_map<char, int> registers{};
    std::vector<Instruction> instructionsList;
    bool halt{false};

    bool canContinue(void);
    void evaluateInstructions(void);
    void cpy(int, char); void cpy(char, char);
    void inc(char);
    void dec(char);
    void jnz(char, int);
    void jnz(int, int);
};

bool Processor::canContinue() {
    if (halt) return false;
    else if (index >= static_cast<int>(instructionsList.size())) return false;
    return true;
}

void Processor::cpy(int x, char y) {
    registers[y] = x;
    index++;
}

void Processor::cpy(char x, char y) {
    registers[y] = registers[x];
    index++;
}

void Processor::inc(char x) {
    registers[x]++;
    index++;
}

void Processor::dec(char x) {
    registers[x]--;
    index++;
}

void Processor::jnz(char x, int y) {
    if (registers[x] == 0) {
        index++;
        return;
    }

    int newIndex = index + y;
    if (newIndex < 0 || newIndex >= static_cast<int>(instructionsList.size())) {
        halt = true;
        return;
    }

    index = newIndex;
}

void Processor::jnz(int x, int y) {
    if (x == 0) {
        index++;
        return;
    }

    int newIndex = index + y;
    if (newIndex < 0 || newIndex >= static_cast<int>(instructionsList.size())) {
        halt = true;
        return;
    }

    index = newIndex;
}

void Processor::evaluateInstructions() {
    while (canContinue()) {
        Instruction i{ instructionsList[static_cast<std::size_t>(index)] };
        switch (i.ins) {
            case COPY:
                if (i.x == '\0') cpy(i.val, i.y); else cpy(i.x, i.y); break;
            case INCREMENT: inc(i.x); break;
            case DECREMENT: dec(i.x); break;
            case JUMP_NOT_ZERO: 
                if (i.x == '\0') jnz(i.val, i.val2); else jnz(i.x, i.val2); break;
            default: throw std::logic_error("Unknown instruction!");
        }
    }
}

int main() {
    auto puzzle{readLines("inputs/2016/day12")};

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
        }
        else if (res[0] == "jnz") {
            i.ins = JUMP_NOT_ZERO;
            if (res[1][0] < 'a' || res[1][0] > 'd') i.val = std::stoi(res[1]);
            else i.x = res[1][0];
            i.val2 = std::stoi(res[2]);
        }
        else throw std::logic_error("Unknown instruction!");

        insList.push_back(i);
    }

    Processor p1{0, 
        {{'a', 0}, {'b', 0}, {'c', 0}, {'d', 0}},
        insList
    };
    p1.evaluateInstructions();
    std::cout << "(Part 1) Register 'a' after running: " << p1.registers['a'] << std::endl;

    Processor p2{0, 
        {{'a', 0}, {'b', 0}, {'c', 1}, {'d', 0}},
        insList
    };
    p2.evaluateInstructions();
    std::cout << "(Part 2) Register 'a' after running with c=1: " << p2.registers['a'] << std::endl;

    return 0;
}
