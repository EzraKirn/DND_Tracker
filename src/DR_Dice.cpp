#include "DR_Dice.h"

int dice_roller::roll_d(int dice) {
  if (dice <= 1) {
    throw std::invalid_argument("Number of dice sides cannot be smaller than 2.");
  }
  // Static engine and distribution initialized once
  static std::random_device              random;
  static std::mt19937                    gen(random());
  static std::uniform_int_distribution<> distrib(1, dice);
  return distrib(gen);
}

[[nodiscard]] int dice_roller::Dice::roll() const {
  int ret = 0;
  for (int i = 0; i < m_rolls; i++) {
    ret += dice_roller::roll_d(m_dice);
  }
  return ret;
}

[[nodiscard]] std::string dice_roller::Dice::get_string() const { return std::to_string(m_rolls) + "d" + std::to_string(m_dice); };

void dice_roller::Dice::parse_string(const std::string& dice_string) {
  m_rolls = std::stoi(dice_string.substr(0, dice_string.find('d')));
  m_dice  = std::stoi(dice_string.substr(dice_string.find('d') + 1));
}

dice_roller::Dice::Dice(int& rolls, int& dice) : m_rolls(rolls), m_dice(dice) {};
dice_roller::Dice::Dice(int rolls, int dice) : m_rolls(rolls), m_dice(dice) {};

dice_roller::Dice::Dice(const std::string& dice_string) { parse_string(dice_string); };
