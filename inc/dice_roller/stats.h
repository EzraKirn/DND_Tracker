#pragma once

#include <algorithm>
#include <array>
#include <format>
#include <numeric>
#include <print>
#include <string>
#include <utility>

#include "dice_roller/dice.h"

namespace dice_roller::stats {

struct stat_roll {
    void print() {
      std::println("{} {}", this->rolls, this->score);
    }

    int         score{0};
    std::string rolls;
};

stat_roll roll_stat_4d6_reroll_below_3() {
  const int dice         = 6;
  const int rerol_bellow = 3;
  const int dice_to_drop = 1;
  const int no_of_rolls  = 4;

  std::array<std::pair<int, int>, no_of_rolls> rolls_array{};

  for (std::pair<int, int>& roll : rolls_array) {
    roll.first = roll_d(dice);
    if (roll.first < rerol_bellow) {
      roll.second = roll_d(dice);
    } else {
      roll.second = roll.first;
    }
  }

  std::ranges::sort(rolls_array, [](const auto& first, const auto& next) { return first.second < next.second; });

  stat_roll stat_roll{
      .score = std::accumulate(
          rolls_array.begin() + dice_to_drop,
          rolls_array.end(),
          0,
          [](int acc, const std::pair<int, int>& pair) { return acc + pair.second; }),
      .rolls = std::format("{}", rolls_array),
  };
  stat_roll.print();
  return stat_roll;
}

stat_roll roll_stat_4d6_reroll_1() {
  const int dice         = 6;
  const int rerol_bellow = 2;
  const int dice_to_drop = 1;
  const int no_of_rolls  = 4;

  std::array<std::pair<int, int>, no_of_rolls> rolls_array{};

  for (std::pair<int, int>& roll : rolls_array) {
    roll.first = roll_d(dice);
    if (roll.first == rerol_bellow) {
      roll.second = roll_d(dice);
    } else {
      roll.second = roll.first;
    }
  }

  std::ranges::sort(rolls_array, [](const auto& first, const auto& next) { return first.second < next.second; });

  stat_roll stat_roll{
      .score = std::accumulate(
          rolls_array.begin() + dice_to_drop,
          rolls_array.end(),
          0,
          [](int acc, const std::pair<int, int>& pair) { return acc + pair.second; }),
      .rolls = std::format("{}", rolls_array),
  };
  stat_roll.print();
  return stat_roll;
}

stat_roll roll_stat_4d6_drop_1_lowest() {
  const int dice         = 6;
  const int dice_to_drop = 1;
  const int no_of_rolls  = 4;

  std::array<int, no_of_rolls> rolls_array{};

  for (int& roll : rolls_array) {
    roll = roll_d(dice);
  }

  std::ranges::sort(rolls_array);

  stat_roll stat_roll{
      .score = std::accumulate(
          rolls_array.begin() + dice_to_drop,
          rolls_array.end(),
          0),
      .rolls = std::format("{}", rolls_array),
  };
  stat_roll.print();
  return stat_roll;
}

stat_roll roll_stat_6d4_drop_1_lowest() {
  const int dice         = 4;
  const int dice_to_drop = 1;
  const int no_of_rolls  = 6;

  std::array<int, no_of_rolls> rolls_array{};

  for (int& roll : rolls_array) {
    roll = roll_d(dice);
  }

  std::ranges::sort(rolls_array);

  stat_roll stat_roll{
      .score = std::accumulate(
          rolls_array.begin() + dice_to_drop,
          rolls_array.end(),
          0),
      .rolls = std::format("{}", rolls_array),
  };
  stat_roll.print();
  return stat_roll;
}

template <std::size_t no_of_stats, typename RollerFunction>
std::array<int, no_of_stats> roll_stats(RollerFunction& func) {
  std::array<int, no_of_stats> scores{};
  for (auto& stat_roll : scores) {
    stat_roll = func().score;
  }
  return scores;
}

}  // namespace dice_roller::stats
