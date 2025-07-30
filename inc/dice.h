#pragma once
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace dice_roller {

[[nodiscard]] int roll_d(int sides);

class Dice {
  private:          // members variable
    int m_rolls{};  // how many times dice will be rolled
    int m_dice{};   // witch dice will be rolled

  public:  // accesors
    [[nodiscard]] int roll() const;

  private:  // internal methods
    void parse_string(const std::string& dice_string);

  public:  // constructors
    explicit Dice(int& rolls, int& dice);
    explicit Dice(int rolls, int dice);
    explicit Dice(const std::string& dice_string);
};
}  // namespace dice_roller
