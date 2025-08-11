#pragma once
#include <any>
#include <cstdint>
#include <print>
#include <variant>

#include "DR_Dice.h"
namespace dice_roller {

enum class TokenType : uint8_t {
  Number,      // XX
  Dice,        // XXdXX
  Plus,        // +
  Minus,       // -
  Multiply,    // *
  Divide,      // /
  LeftParen,   // (
  RightParen,  // )
};

using TokenValue = std::variant<
    std::monostate,      // for operators values are same as type so monostate is used
    int,                 // for numbers
    dice_roller::Dice>;  // for dice expresions

class Token {
  private:  // member variables
    TokenType  m_token_type;
    TokenValue m_token_value;

    // constructor
  public:
    /**
     * @brief OPERATOR Constructor for token from operator string
     *
     * @param value Initializates token, based on given value token type is asigned automagicly.
     */
    explicit Token(const std::string& value);  // constructor for operators

    /**
     * @brief NUMBER Constructor for token from ints
     *
     * @param value Initializates token, based on given value token type is asigned automagicly.
     */
    explicit Token(const int& value);  // constructor for numbers

    /**
     * @brief DICE Constructor for token from dice objects
     *
     * @param value Initializates token, based on given value token type is asigned automagicly.
     */
    explicit Token(dice_roller::Dice value);  // constructor for dices

    // internal functions
  private:
    [[nodiscard]] std::string token_type_to_string() const;
    [[nodiscard]] std::string token_value_to_string() const;

    // acesors
  public:
    void                     print() const;
    [[nodiscard]] TokenType  get_type() const;
    [[nodiscard]] TokenValue get_value() const;
};
}  // namespace dice_roller
