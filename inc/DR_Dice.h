#pragma once
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace dice_roller {

/**
 * @brief Symulate dice roll.
 *
 * @param dice Number of sides that dice have
 * @return Number rolled
 */
[[nodiscard]] int roll_d(int dice);

class Dice {
  private:          // members variable
    int m_rolls{};  // how many times dice will be rolled
    int m_dice{};   // witch dice will be rolled

  public:  // accesors
    /**
     * @brief Rolls given dice string.
     * This will be different on every call.
     *
     * @return Sum off all dice rolls.
     */
    [[nodiscard]] int roll() const;
    /**
     * @brief Return dice roll string
     *
     * @return Dice roll string formatted as "m_rollsdm_dice"
     */
    [[nodiscard]] std::string get_string() const;

  private:  // internal methods
    /**
     * @brief Used in contruction from string.
     *
     * @param dice_string Dice roll string formatted as "rollsddice". d is delimeter between 2 ints.
     */
    void parse_string(const std::string& dice_string);

  public:  // constructors
    /**
     * @brief Represents multiple rolls of the same dice.
     * Its like normal dice roll notation "xDx"
     * In this class is "rolls D dice"
     * This class is meant to be used as token in dice_string.
     *
     * @param rolls How many tmies dice will be rolled
     * @param dice Witch dice to roll
     */
    explicit Dice(int& rolls, int& dice);

    /**
     * @brief Represents multiple rolls of the same dice.
     * Its like normal dice roll notation "xDx"
     * In this class is "rolls D dice"
     * This class is meant to be used as token in dice_string.
     *
     * @param rolls How many tmies dice will be rolled
     * @param dice Witch dice to roll
     */
    explicit Dice(int rolls, int dice);

    /**
     * @brief Represents multiple rolls of the same dice.
     * Its like normal dice roll notation "xDx"
     * In this class is "rolls D dice"
     * This class is meant to be used as token in dice_string.
     *
     * @param dice_string String representation of "rolls D dice"
     */
    explicit Dice(const std::string& dice_string);
};
}  // namespace dice_roller
