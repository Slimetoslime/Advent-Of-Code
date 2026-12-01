#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

using llu = unsigned long long;

enum Operator {hlf, tpl, inc, jmp, jie, jio};
struct Instruction {
    Operator op;
    char reg;
    int offset;
};

llu simulateProgram(const std::vector<Instruction>& program, std::unordered_map<char, llu> registers) {
    int ip{ 0 };
    while (ip >= 0 && ip < static_cast<int>(program.size())) {
        const Instruction& ins{ program[static_cast<std::size_t>(ip)] };

        switch (ins.op) {
            case hlf: registers[ins.reg] /= 2; ++ip; break;
            case tpl: registers[ins.reg] *= 3; ++ip; break;
            case inc: registers[ins.reg] += 1; ++ip; break;
            case jmp: ip += ins.offset; break;
            case jie:
                if (registers[ins.reg] % 2 == 0) ip += ins.offset;
                else ++ip;
                break;
            case jio:
                if (registers[ins.reg] == 1) ip += ins.offset;
                else ++ip;
                break;
        }
    }
    
    return registers['b'];
}

int main() {
    auto puzzle{readLines("inputs/2015/day23")};
    std::regex changeValuePattern{ "(hlf|tpl|inc) (\\w)" };
    std::regex jumpPattern{ "(?:jmp) (\\+|-)(\\d+)" };
    std::regex conditionalJumpPattern{ "(jie|jio) (\\w), (\\+|-)(\\d+)" };

    std::vector<Instruction> program;
    for (const std::string& line: puzzle) {
        Instruction ins;
        std::smatch res;

        if (std::regex_match(line, res, changeValuePattern)) {
            if (res[1] == "hlf") ins.op = hlf;
            else if (res[1] == "tpl") ins.op = tpl;
            else ins.op = inc;

            ins.reg = res[2].str()[0];
        } else if (std::regex_match(line, res, jumpPattern)) {
            ins.op = jmp;
            ins.offset = std::stoi(res[2]);
            if (res[1] == "-") ins.offset *= -1;
        } else if (std::regex_match(line, res, conditionalJumpPattern)) {
            if (res[1] == "jie") ins.op = jie;
            else ins.op = jio;

            ins.reg = res[2].str()[0];

            ins.offset = std::stoi(res[4]);
            if (res[3] == "-") ins.offset *= -1;
        } else {
            throw std::logic_error("Unknown command!");
        }

        program.push_back(ins);
    }

    std::unordered_map<char, llu> registersA{ {'a', 0}, {'b', 0} };
    std::cout << "(Part 1) Simulated register 'b' value: " << simulateProgram(program, registersA) << std::endl;
    std::unordered_map<char, llu> registersB{ {'a', 1}, {'b', 0} };
    std::cout << "(Part 2) Simulated register 'b' value with 'a' = 1: " << simulateProgram(program, registersB) << std::endl;
    
    return 0;
}
