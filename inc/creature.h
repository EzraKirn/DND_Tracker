#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>

#include "stats.h"

#ifndef CREATURE_H
#define CREATURE_H

class Creature {
  private:
    std::string name;
    std::string race;
    int         max_HP;
    int         THP;
    int         current_HP;

    int prof_bonus{3};

    std::unordered_map<std::string, stats::ability> abilities;
    std::unordered_map<std::string, stats::skill>   skills;

  public:
    Creature();
    Creature(Creature &&)                 = default;
    Creature(const Creature &)            = default;
    Creature &operator=(Creature &&)      = default;
    Creature &operator=(const Creature &) = default;
    ~Creature();

    // listers
    void list_skills();
    void list_abilities();

    stats::ability &ability(const std::string &ab_name) { return abilities.at(ab_name); }
    stats::skill   &skill(const std::string &sk_name) { return skills.at(sk_name); }

    void get_ability(std::string name);
    void get_skill(std::string name);

  private:
};

#endif  // CREATURE_H
