#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

int bossHealth, bossDamage, bossArmor;
bool winsAgainstBoss(int damage, int armor) {
    int health{100};
    int boss{bossHealth};

    bool playerTurn{true};
    while ((health > 0) && (boss > 0)) {
        if (playerTurn) boss -= std::max((damage - bossArmor), 1);
        else health -= std::max((bossDamage - armor), 1);
        playerTurn = !playerTurn;
    }

    return health > 0;
}

struct Item {
    int cost;
    int damage;
    int armor;
};

std::unordered_map<std::string, int> cache;
const std::vector<Item> rings{Item(25, 1, 0), Item(50, 2, 0), Item(100, 3, 0), Item(20, 0, 1), Item(40, 0, 2), Item(80, 0, 3)};
int chooseRings(size_t i, int damage, int armor, int taken, bool lose) {
    if (!lose && winsAgainstBoss(damage, armor)) return 0;
    if (taken == 2 || i >= rings.size()) {
        if (lose && !winsAgainstBoss(damage, armor)) return 0;
        return (lose) ? INT_MIN : INT_MAX;
    }

    std::string key{std::to_string(i) + "," + std::to_string(damage) + "," + std::to_string(armor) + "," + std::to_string(taken)};
    if (cache.contains(key)) return cache[key];

    Item curr{rings[i]};
    int take{chooseRings(i+1, damage + curr.damage, armor + curr.armor, taken+1, lose)};
    if (take != ((lose) ? INT_MIN : INT_MAX)) take += curr.cost;
    int leave{chooseRings(i+1, damage, armor, taken, lose)};

    cache[key] = (lose) ? std::max(take, leave) : std::min(take, leave);
    return cache[key];
}

const std::vector<Item> armors{Item(0, 0, 0), Item(13, 0, 1), Item(31, 0, 2), Item(53, 0, 3), Item(75, 0, 4), Item(102, 0, 5)};
int chooseArmor(int damage, int armor, bool lose) {
    int res{(lose) ? INT_MIN : INT_MAX};
    for (const Item& i: armors) {
        int totalCost{chooseRings(0, damage, armor + i.armor, 0, lose)};
        if (lose && totalCost != INT_MIN) res = std::max(totalCost + i.cost, res);
        else if (totalCost != INT_MAX) res = std::min(totalCost + i.cost, res);
    }
    return res;
}

const std::vector<Item> swords{Item(8, 4, 0), Item(10, 5, 0), Item(25, 6, 0), Item(40, 7, 0), Item(74, 8, 0)};
int chooseSword(bool lose) {
    cache.clear();
    int res{(lose) ? INT_MIN : INT_MAX};
    for (const Item& i: swords) {
        int totalCost{chooseArmor(i.damage, 0, lose)};
        if (lose && totalCost != INT_MIN) res = std::max(totalCost + i.cost, res);
        else if (totalCost != INT_MAX) res = std::min(totalCost + i.cost, res);
    }
    return res;
}

int main() {
    auto puzzle{readLines("inputs/2015/day21")};
    std::regex linePattern{ "(.+): (\\d+)" };

    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            if (res[1] == "Hit Points") bossHealth = std::stoi(res[2]);
            else if (res[1] == "Damage") bossDamage = std::stoi(res[2]);
            else if (res[1] == "Armor") bossArmor = std::stoi(res[2]);
            else throw std::logic_error("Unknown property!");
        }
    }

    std::cout << "(Part 1) Lowest cost to win: " << chooseSword(false) << std::endl;
    std::cout << "(Part 2) Highest cost to lose: " << chooseSword(true) << std::endl;
    
    return 0;
}
