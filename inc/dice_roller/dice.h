#pragma once
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace dice_roller {

[[nodiscard]] int roll_d(int sides) {
  if (sides <= 1) {
    throw std::invalid_argument("Number of dice sides cannot be smaller than 2.");
  }
  // Static engine and distribution initialized once
  static std::random_device              random;
  static std::mt19937                    gen(random());
  static std::uniform_int_distribution<> distrib(1, sides);
  return distrib(gen);
}

std::pair<int, int> parse_dice_string(const std::string& input) {
  return std::make_pair(
      std::stoi(input.substr(0, input.find('d'))),
      std::stoi(input.substr(input.find('d') + 1)));
}

std::pair<int, std::string> multi_dice_roll(std::pair<int, int> input) {
  std::pair<int, std::string> ret;
  ret.second.append("(");
  for (int i = 0; i < input.first; i++) {
    int roll = roll_d(input.second);
    ret.first += roll;
    ret.second.append(std::to_string(roll));
    ret.second.append(",");
  }
  ret.second.pop_back();
  ret.second.append(")");
  return ret;
}

}  // namespace dice_roller
