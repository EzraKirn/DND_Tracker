#include "stats.h"

void stats::skill::toggle_prof() {
  if (prof && expr) {
    prof = false;
    expr = false;
  } else {
    prof = !prof;
  }
}
void stats::skill::toggle_expr() {
  if (!prof || !expr) {
    prof = true;
    expr = true;
  } else {
    expr = !expr;
  }
}

[[nodiscard]] std::string stats::skill::get_parent_ability_name() { return parent_ability_name; };
[[nodiscard]] bool        stats::skill::get_prof() const { return prof; }
[[nodiscard]] bool        stats::skill::get_expr() const { return expr; }
[[nodiscard]] int         stats::skill::get_skill_bomus(int prof_bonus) { return parent_ability->get_ability_mod() + prof_bonus * prof * (expr + 1); }

void               stats::ability::toggle_save() { save = !save; }
void               stats::ability::set_score(int score) { this->score = score; }
[[nodiscard]] bool stats::ability::get_save() const { return save; }
[[nodiscard]] int  stats::ability::get_score() const { return score; }
[[nodiscard]] int  stats::ability::get_ability_mod() { return (score - 10) / 2; }
[[nodiscard]] int  stats::ability::get_ability_save_mod(int prof_bonus) { return this->get_ability_mod() + (save ? prof_bonus : 0); }
