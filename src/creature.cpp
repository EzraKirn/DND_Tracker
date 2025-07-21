#include "creature.h"

#include <string>
#include <utility>

#include "stats.h"

Creature::Creature() {
  // fill abilities maps
  for (const std::string &ab_name : stats::abilities_list) {
    stats::ability ability;
    abilities[ab_name] = ability;
  }

  // fill sills maps
  for (const std::pair<std::string, std::string> &sk_ab_pair : stats::stills_list) {
    auto &ability_ref = abilities[sk_ab_pair.second];  // ability by name
    // stats::skill skill(sk_ab_pair.first, &ability_ref);
    skills.emplace(sk_ab_pair.first, stats::skill(sk_ab_pair.second, &ability_ref));  // Move into map
  }
}

Creature::~Creature() = default;

char bool_to_sign(bool input) {
  char ret = ' ';
  if (input) {
    ret = 'x';
  } else {
    ret = ' ';
  }
  return ret;
}

void Creature::list_skills() {
  const int TAB       = 25;  // Column width
  const int small_TAB = 5;   // Column width

  // clang-format off
  std::cout << std::left << std::setw(TAB)       << "Name"
            << std::left << std::setw(small_TAB) << "Prof"
            << std::left << std::setw(small_TAB) << "Expr"
            << std::left << std::setw(small_TAB) << "Mod"
            << '\n';
  // clang-format on
  for (auto &[sk_name, skill] : skills) {
    std::string name = skill.get_parent_ability_name();
    name.append(".");
    name.append(sk_name);
    // clang-format off
      std::cout << std::left << std::setw(TAB) << name
                << std::left << std::setw(small_TAB) << bool_to_sign(skill.get_prof()) 
                << std::left << std::setw(small_TAB) << bool_to_sign(skill.get_expr()) 
                << std::left << std::setw(small_TAB) << skill.get_skill_bomus(prof_bonus)
                << '\n';
    // clang-format on
  }
};

void Creature::list_abilities() {
  const int TAB = 10;  // Column width
  // clang-format off
  std::cout << std::left << std::setw(TAB) << "Name"
            << std::left << std::setw(TAB) << "Value"
            << std::left << std::setw(TAB) << "Mod"
            << std::left << std::setw(TAB) << "Save"
            << std::left << std::setw(TAB) << "Save mod"
            << '\n';
  // clang-format on
  for (const auto &[ab_name, ability] : abilities) {
    // clang-format off
    std::cout << std::left << std::setw(TAB) << ab_name
              << std::left << std::setw(TAB) << abilities.find(ab_name)->second.get_score()
              << std::left << std::setw(TAB) << abilities.find(ab_name)->second.get_ability_mod()
              << std::left << std::setw(TAB) << bool_to_sign(abilities.find(ab_name)->second.get_save())
              << std::left << std::setw(TAB) << abilities.find(ab_name)->second.get_ability_save_mod(prof_bonus)
              << '\n';
    // clang-format on
  }
};
