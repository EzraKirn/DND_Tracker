#include <algorithm>
#include <iostream>

#include "creature.h"

int main() {
  Creature player;

  player.ability("STR").set_score(12);
  player.ability("DEX").set_score(16);
  player.ability("CON").set_score(16);
  player.ability("INT").set_score(14);
  player.ability("WIS").set_score(16);
  player.ability("CHA").set_score(18);

  player.ability("DEX").toggle_save();
  player.ability("INT").toggle_save();

  player.skill("Stealth").toggle_prof();
  player.skill("Perception").toggle_expr();
  player.skill("Persuasion").toggle_expr();
  player.skill("Intimidation").toggle_prof();

  player.list_abilities();
  std::cout << '\n'
            << '\n';
  player.list_skills();
  return 0;
}
