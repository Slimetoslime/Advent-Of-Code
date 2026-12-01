#include "Processing.h"
#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

int cellSize{30};
std::size_t rows{6}, cols{50};
std::vector<std::vector<bool>> grid(rows, std::vector<bool>(cols, false));

enum Action {TurnOn, RotateRow, RotateColumn};
struct Instruction {
    Action act;
    std::size_t a, b;

    void rotateRowByOne(void);
    void rotateColumnByOne(void);

    void turnOn(void);
    void rotateRow(void);
    void rotateColumn(void);
};

void Instruction::turnOn() {
    for (std::size_t r{ 0 }; r < b; ++r) {
        for (std::size_t c{ 0 }; c < a; ++ c) {
            grid[r][c] = true;
        }
    }
}
void Instruction::rotateRowByOne() {
    bool last{ grid[a][grid[a].size()-1] };
    for (std::size_t c{ grid[a].size()-1 }; c > 0; --c) {
        grid[a][c] = grid[a][c-1];
    }
    grid[a][0] = last;
}
void Instruction::rotateRow() {
    for (std::size_t i{ 0 }; i < b; ++i) rotateRowByOne();
}
void Instruction::rotateColumnByOne() {
    bool last{ grid[grid.size() - 1][a] };
    for (std::size_t r{ grid.size() - 1 }; r > 0; --r) {
        grid[r][a] = grid[r-1][a];
    }
    grid[0][a] = last;
}
void Instruction::rotateColumn() {
    for (std::size_t i{ 0 }; i < b; ++i) rotateColumnByOne();
}

void advance(Instruction instruction) {
    switch (instruction.act) {
        case TurnOn: instruction.turnOn(); break;
        case RotateRow: instruction.rotateRow(); break;
        case RotateColumn: instruction.rotateColumn(); break;
        default: throw std::logic_error("Unknown instruction!");
    }
}

int countLightsOn() {
    int res{ 0 };
    for (std::size_t r{ 0 }; r < rows; ++r) {
        for (std::size_t c{ 0 }; c < cols; ++c) {
            if (grid[r][c]) res++;
        }
    }

    return res;
}

struct Sketch : public Processing::PApplet {
    void settings() override;
    void setup()    override;
    void draw()     override;
};

void Sketch::settings() {
    size(cols * cellSize, rows * cellSize);
}

std::size_t index{ 0 };
std::vector<Instruction> instructions;
void Sketch::setup() {
    textFont(createFont("Calibri.ttf", 36));
    instructions.clear();
    index = 0;

    auto puzzle{ readLines("inputs/2016/day8") };
    std::regex turnOnPattern{ R"(rect (\d+)x(\d+))" };
    std::regex rotateRowPattern{ R"(rotate row y=(\d+) by (\d+))" };
    std::regex rotateColumnPattern{ R"(rotate column x=(\d+) by (\d+))" };

    for (const std::string& line: puzzle) {
        Instruction i;
        std::smatch res;
        if (std::regex_match(line, res, turnOnPattern)) {
            i.act = TurnOn;
        } else if (std::regex_match(line, res, rotateRowPattern)) {
            i.act = RotateRow;
        } else if (std::regex_match(line, res, rotateColumnPattern)) {
            i.act = RotateColumn;
        } else throw std::logic_error("Unknown instruction!");
        i.a = static_cast<std::size_t>(std::stoi(res[1]));
        i.b = static_cast<std::size_t>(std::stoi(res[2]));
        instructions.push_back(i);
    }
}

unsigned long lastUpdate{ 0 };
constexpr unsigned long delayMs{ 100 };
bool finished{ false };
void Sketch::draw() {
    background(255);

    unsigned long now{ millis() };

    if (!finished && now - lastUpdate >= delayMs) {
        lastUpdate = now;
        if (index < instructions.size()) {
            advance(instructions[index]);
            index++;
        } else {
            finished = true;
            noLoop();
        }
    }

    // Filled cells
    noStroke();
    for (std::size_t r{ 0 }; r < rows; ++r) {
        for (std::size_t c{ 0 }; c < cols; ++c) {
            if (grid[r][c]) {
                fill(252, 186, 3);
                rect(c * cellSize, r * cellSize, cellSize, cellSize);
            }
        }
    }

    // Grid lines
    stroke(0);
    strokeWeight(1);

    for (std::size_t c{ 0 }; c <= cols; ++c) {
        std::size_t x{ c * cellSize };
        line(x, 0, x, height);
    }

    for (std::size_t r{ 0 }; r <= rows; ++r) {
        std::size_t y{ r * cellSize };
        line(0, y, width, y);
    }

    if (finished) {
        std::string res{"(Part 1) Number of lights on: "};
        res += std::to_string(countLightsOn());

        fill(0, 0, 0);
        text(res, 100, 75);
    }
}

int main() {
    Sketch sketch;
    sketch.run();

    return 0;
}
