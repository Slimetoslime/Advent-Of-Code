#include "fileReader.h"
#include <iostream>
#include <string>
#include <regex>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <algorithm>

int bossDamage;

struct Spell {
    int mana;
    int damage;
    int heal;
};

struct GameState {
    int bossHealth;
    int playerHealth;
    int playerMana;
    int playerArmor;
    
    int shieldDuration;
    int poisonDuration;
    int rechargeDuration;
};

void applyEffect(GameState& curr) {
    curr.playerArmor = 0;

    if (curr.shieldDuration > 0) {
        curr.playerArmor = 7;
        --curr.shieldDuration;
    }
    if (curr.poisonDuration > 0) {
        curr.bossHealth -= 3;
        --curr.poisonDuration;
    }
    if (curr.rechargeDuration > 0) {
        curr.playerMana += 101;
        --curr.rechargeDuration;
    }
}

std::string makeKey(const GameState& curr) {
    return std::to_string(curr.bossHealth) + "," +
        std::to_string(curr.playerHealth) + "," +
        std::to_string(curr.playerMana) + "," +
        std::to_string(curr.shieldDuration) + "," +
        std::to_string(curr.poisonDuration) + "," +
        std::to_string(curr.rechargeDuration);
}

/*
    Third option is the Shield: Increases armor by 7.
    Fourth option is the Poison: Damages boss by 3.
    Fifth option is the Recharge: Increases mana by 101.
*/
const std::vector<Spell> spells{ Spell(53, 4, 0), Spell(73, 2, 2), Spell(113, 0, 0), Spell(173, 0, 0), Spell(229, 0, 0) };
std::unordered_map<std::string, int> cache;
int getLowestMana(GameState curr, bool hardMode) {
    if (hardMode) --curr.playerHealth;
    if (curr.bossHealth <= 0) return 0;
    if (curr.playerHealth <= 0) return INT_MAX;

    applyEffect(curr);
    if (curr.bossHealth <= 0) return 0;

    std::string key{ makeKey(curr) };
    if (cache.contains(key)) return cache[key];
    
    int lowestMana{ INT_MAX };
    for (std::size_t i{ 0 }; i < spells.size(); ++i) {
        Spell s{ spells[i] };
        if (s.mana > curr.playerMana) continue;
        if (i == 2 && curr.shieldDuration > 0) continue;
        if (i == 3 && curr.poisonDuration > 0) continue;
        if (i == 4 && curr.rechargeDuration > 0) continue;

        GameState next{ curr };
        next.playerMana -= s.mana;

        next.bossHealth -= s.damage;
        next.playerHealth += s.heal;

        switch (i) {
            case 2: next.shieldDuration = 6; break;
            case 3: next.poisonDuration = 6; break;
            case 4: next.rechargeDuration = 5; break;
            default: break;
        }

        if (next.bossHealth <= 0) lowestMana = std::min(lowestMana, s.mana);
        else {
            applyEffect(next);
            if (next.bossHealth <= 0) lowestMana = std::min(lowestMana, s.mana);
            else {
                next.playerHealth -= std::max(1, bossDamage - next.playerArmor);
                if (next.playerHealth > 0) {
                    int remaining{ getLowestMana(next, hardMode) };
                    if (remaining != INT_MAX) lowestMana = std::min(remaining + s.mana, lowestMana);
                }
            }
        }
    }

    cache[key] = lowestMana;
    return lowestMana;
}

int main() {
    auto puzzle{readLines("inputs/2015/day22")};
    int bossHealth;
    std::regex linePattern{ "(.+): (\\d+)" };

    for (std::string line: puzzle) {
        std::smatch res;
        if (std::regex_match(line, res, linePattern)) {
            if (res[1] == "Hit Points") bossHealth = std::stoi(res[2]);
            else if (res[1] == "Damage") bossDamage = std::stoi(res[2]);
            else throw std::logic_error("Unknown property!");
        }
    }

    std::cout << "(Part 1) Lowest mana expended: " << getLowestMana(GameState(bossHealth, 50, 500, 0, 0, 0, 0), false) << std::endl;
    cache.clear();
    std::cout << "(Part 2) Lowest mana expended on hard mode: " << getLowestMana(GameState(bossHealth, 50, 500, 0, 0, 0, 0), true) << std::endl;
    
    return 0;
}
