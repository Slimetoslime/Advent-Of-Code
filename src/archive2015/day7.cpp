#include "fileReader.h"
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <regex>

enum ops {
    opERR, opSET, opNOT, opAND, opOR, opLST, opRST
};

ops stoop(const std::string& s) {
    if (s == "OR") {
        return opOR;
    } else if (s == "AND") {
        return opAND;
    } else if (s == "LSHIFT") {
        return opLST;
    } else if (s == "RSHIFT") {
        return opRST;
    } else {
        return opERR;
    }
}

using stype = std::uint16_t;

bool isNumberic(const std::string& s) {
    return std::all_of(s.begin(), s.end(), ::isdigit);
}

struct gate {
    ops op{opERR};
    std::string left{""};
    std::string right{""};
    bool hasValueSet{false};
    stype value{0};
};

class logic {
    // (key, value) pair means (output, gate to determine/value of the gate)
    std::unordered_map<std::string, gate> circuit{};
    stype getOutput(const std::string&);

    public:
    stype findOutput(const std::string&);
    void listValues(void); // Outputs the table of wire values
    void reset(void); // Sets the hasValueSet of every gate to be 'false', effectively resetting the value in every gate.
    void addGate(const std::string& wire, gate g) {circuit[wire] = g;};
    gate& getGate(const std::string& wire) {return circuit[wire];};
};

stype logic::getOutput(const std::string& numOrWire) {
    if (isNumberic(numOrWire)) return static_cast<stype>(std::stoul(numOrWire));
    else return findOutput(numOrWire);
}
stype logic::findOutput(const std::string& wire) {
    if (!circuit.contains(wire)) {
        throw std::logic_error("Wire not found!");
    }

    gate& g = circuit[wire];
    if (g.hasValueSet) return g.value;
    else {
        stype r;
        switch (g.op) {
            case opERR: throw std::logic_error("Operator not found!");
            case opSET: r = getOutput(g.left); break;
            case opNOT: r = ~getOutput(g.left); break;
            case opAND: r = getOutput(g.left) & getOutput(g.right); break;
            case opOR: r = getOutput(g.left) | getOutput(g.right); break;
            case opLST: r = static_cast<stype>(getOutput(g.left) << getOutput(g.right)); break;
            case opRST: r = static_cast<stype>(getOutput(g.left) >> getOutput(g.right)); break;
        }
        g.hasValueSet = true;
        g.value = r;
        return r;
    }
}
void logic::listValues() {
    for (auto& entry: circuit) {
        std::cout << entry.first << ": " << findOutput(entry.first) << std::endl;
    }
};
void logic::reset() {
    for (auto& entry: circuit) {
        entry.second.hasValueSet = false;
    }
};

int main() {
    auto puzzle{readLines("inputs/2015/day7.txt")};
    std::regex assignOp{ "(\\w+) -> (\\w+)" };
    std::regex notOp{ "NOT (\\w+) -> (\\w+)" };
    std::regex binaryOp{ "(\\w+) (AND|OR|LSHIFT|RSHIFT) (\\w+) -> (\\w+)" }; 

    logic circuit;
    for (const std::string& instruction: puzzle) {
        std::smatch fields;
        gate g;

        if (std::regex_match(instruction, fields, assignOp)) {
            g.op = opSET;
            g.left = fields[1];
            circuit.addGate(fields[2], g);
        } else if (std::regex_match(instruction, fields, notOp)) {
            g.op = opNOT;
            g.left = fields[1];
            circuit.addGate(fields[2], g);
        } else if (std::regex_match(instruction, fields, binaryOp)) {
            g.op = stoop(fields[2]);
            g.left = fields[1];
            g.right = fields[3];
            circuit.addGate(fields[4], g);
        } else {
            throw std::logic_error("Unknown instruction!");
        }
    }

    stype aValue = circuit.findOutput("a");
    std::cout << "(Part 1) Value of 'a' wire: " << aValue << std::endl;

    circuit.reset();
    gate b;
    b.op = opSET;
    b.left = std::to_string(aValue);
    b.hasValueSet = true;
    b.value = aValue;
    circuit.addGate("b", b);

    aValue = circuit.findOutput("a");
    std::cout << "(Part 2) Value of 'a' wire, again: " << aValue << std::endl;

    return 0;
}
