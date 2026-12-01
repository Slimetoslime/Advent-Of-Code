#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <queue>
#include <unordered_map>
#include <vector>
#include <algorithm>

enum CommandType{SET, GIVE};
struct Command {
    int lowBot{ -1 }, highBot{ -1 };
    bool isLowOutput{ false }, isHighOutput{ false };
};

std::queue<int> readyBots{};
std::unordered_map<int, std::vector<int>> bots{};
void giveToBot(int bot, int val) {
    bots[bot].push_back(val);
    if (bots[bot].size() == 2) readyBots.push(bot);
}

int main() {
    auto puzzle{readLines("inputs/2016/day10")};
    std::regex setPattern{ R"(value (\d+) goes to bot (\d+))" };
    std::regex givePattern{ R"(bot (\d+) gives low to (bot|output) (\d+) and high to (bot|output) (\d+))" };

    std::unordered_map<int, int> outputs;
    std::unordered_map<int, Command> graph;
    // Key: "From" bot number
    // Value: List of commands that are connected to the bot

    for (const std::string& line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, setPattern)) {
            giveToBot(std::stoi(res[2]), std::stoi(res[1]));
        } else if (std::regex_match(line, res, givePattern)) {
            Command c{
                std::stoi(res[3]), std::stoi(res[5]),
                res[2] == "output", res[4] == "output" 
            };

            graph[std::stoi(res[1])] = c;
        } else throw std::logic_error("Unknown command!");
    }

    int res{ -1 };
    while (!readyBots.empty()) {
        const int popped{ readyBots.front() }; readyBots.pop();
        std::vector<int>& chips{ bots.at(popped) };

        const int low{ std::min(chips[0], chips[1]) }, high{ std::max(chips[0], chips[1]) };
        if (low == 17 && high == 61) res = popped;

        const Command& c{ graph.at(popped) };
        if (c.isLowOutput) outputs[c.lowBot] = low;
        else giveToBot(c.lowBot, low);
        if (c.isHighOutput) outputs[c.highBot] = high;
        else giveToBot(c.highBot, high);

        chips.clear();
    }

    std::cout << "(Part 1) Handled 17 and 61: " << res << std::endl;
    std::cout << "(Part 2) Product of Outputs 0, 1, 2: " << outputs[0] * outputs[1] * outputs[2] << std::endl;

    return 0;
}
