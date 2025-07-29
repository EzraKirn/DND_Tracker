#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <format>
#include <print>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "dice_roller/dice.h"

namespace dice_roller::parser {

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

class DiceRollString {
  public:
    std::string        m_dice_roll_string;
    std::vector<Token> m_dice_roll_tokens;
    int                m_value;

    // internal functions
  private:
    void f_validate_string();
    void f_tokenize();
    void f_simplyfy_dice_to_number();
    void f_simplyfy_PNP();
    void f_simplyfy_NON();
    void f_evaluate();

    // constructors and destructors
  public:
    DiceRollString();
    DiceRollString(DiceRollString&&)                 = default;
    DiceRollString(const DiceRollString&)            = default;
    DiceRollString& operator=(DiceRollString&&)      = default;
    DiceRollString& operator=(const DiceRollString&) = default;
    ~DiceRollString();

  private:
};

DiceRollString::DiceRollString() {
}

DiceRollString::~DiceRollString() {
}

class Token {
    //
    // member variables
  private:
    TokenType   m_token_type;
    std::string m_value;

    // constructor
  public:
    explicit Token(std::string value) : m_value(std::move(value)) {
      this->m_token_type = validate_detect_type(this->m_value);  // assign type during construction
    }

    // internal functions
  private:
    static bool is_number(const std::string& input) {
      return !input.empty() && std::ranges::all_of(input.begin(), input.end(), ::isdigit);
    }

    static bool is_dice(const std::string& input) {
      size_t d_pos = input.find('d');
      return is_number(input.substr(0, d_pos)) && is_number(input.substr(d_pos + 1));
    }

    static TokenType validate_detect_type(const std::string& input) {
      if (input == "+") { return TokenType::Plus; }
      if (input == "-") { return TokenType::Minus; }
      if (input == "*") { return TokenType::Multiply; }
      if (input == "/") { return TokenType::Divide; }
      if (input == "(") { return TokenType::LeftParen; }
      if (input == ")") { return TokenType::RightParen; }
      if (is_number(input)) { return TokenType::Number; }
      if (is_dice(input)) { return TokenType::Dice; }
      throw std::invalid_argument("Unknown token: \"" + input + "\"");
    }

    [[nodiscard]] std::string token_type_to_string() const {
      switch (m_token_type) {
        case TokenType::Number    : return "Number";
        case TokenType::Dice      : return "Dice";
        case TokenType::Plus      : return "Plus";
        case TokenType::Minus     : return "Minus";
        case TokenType::Multiply  : return "Multiply";
        case TokenType::Divide    : return "Divide";
        case TokenType::LeftParen : return "LeftParen";
        case TokenType::RightParen: return "RightParen";
        default                   : return "Unknown";
      }
    }

    // acesors
  public:
    void                      print() const { std::println("{:<10} {:<10}", m_value, token_type_to_string()); }
    [[nodiscard]] TokenType   get_type() const { return m_token_type; }
    [[nodiscard]] std::string get_value() const { return m_value; }
};

std::vector<Token> tokenize(std::string& input) {
  const std::string  delimiters = "-+/*()";
  std::vector<Token> tokens;

  // Skip whitespace at the front
  input.erase(std::remove_if(input.begin(), input.end(), ::isspace), input.end());

  while (!input.empty()) {
    // Operator/Delimiter token
    if (delimiters.find(input.front()) != std::string::npos) {
      // std::println("{}", input.substr(0, 1));
      tokens.emplace_back(input.substr(0, 1));
      input.erase(0, 1);
    } else {
      size_t next_del_pos = input.find_first_of(delimiters);
      // std::println("{}", input.substr(0, next_del_pos));
      tokens.emplace_back(input.substr(0, next_del_pos));
      input.erase(0, next_del_pos);
    }
  }

  return tokens;
}

Token eval_dice(const Token& dice_token) {
  if (dice_token.get_type() != TokenType::Dice) {
    throw std::invalid_argument("Provided token is not dice.");
  }
  int ret        = 0;
  int dice       = std::stoi(dice_token.get_value().substr(dice_token.get_value().find('d') + 1));
  int roll_count = std::stoi(dice_token.get_value().substr(0, dice_token.get_value().find('d')));
  for (int i = 0; i < roll_count; i++) {
    ret += dice_roller::roll_d(dice);
  }
  return Token(std::to_string(ret));
}

void symplyfy_tokens(std::vector<Token>& tokens) {
  bool changed = true;

  while (changed) {
    changed = false;

    for (size_t i = 0; i + 2 < tokens.size(); ++i) {
      // Pattern: Number OP Number
      if (tokens[i].get_type() == TokenType::Number &&
          (tokens[i + 1].get_type() == TokenType::Plus ||
           tokens[i + 1].get_type() == TokenType::Minus ||
           tokens[i + 1].get_type() == TokenType::Multiply ||
           tokens[i + 1].get_type() == TokenType::Divide) &&
          tokens[i + 2].get_type() == TokenType::Number) {
        std::println("Detected Number OP Number:");

        int lhs    = std::stoi(tokens[i].get_value());
        int rhs    = std::stoi(tokens[i + 2].get_value());
        int result = 0;

        switch (tokens[i + 1].get_type()) {
          case TokenType::Plus    : result = lhs + rhs; break;
          case TokenType::Minus   : result = lhs - rhs; break;
          case TokenType::Multiply: result = lhs * rhs; break;
          case TokenType::Divide:
            if (rhs == 0) {
              throw std::runtime_error("Division by zero");
            }
            result = lhs / rhs;
            break;
          default:
            break;
        }

        // Erase the three tokens (Number OP Number)
        tokens.erase(tokens.begin() + i, tokens.begin() + i + 3);

        if (result < 0) {
          // Insert Minus token
          tokens.insert(tokens.begin() + i, Token("-"));
          // Insert positive number token with abs(result)
          tokens.insert(tokens.begin() + i + 1, Token(std::to_string(-result)));
        } else {
          // Insert Number token with result
          tokens.insert(tokens.begin() + i, Token(std::to_string(result)));
        }

        changed = true;  // Restart scanning from beginning
        break;
      }

      // Pattern: LeftParen Number RightParen
      if (tokens[i].get_type() == TokenType::LeftParen &&
          tokens[i + 1].get_type() == TokenType::Number &&
          tokens[i + 2].get_type() == TokenType::RightParen) {
        std::println("Detected LeftParen Number RightParen:");

        // Erase RightParen first, then LeftParen to avoid invalidation
        tokens.erase(tokens.begin() + i + 2);
        tokens.erase(tokens.begin() + i);

        changed = true;  // Restart scanning from beginning
        break;
      }
    }
  }
}

int eval_tokens(std::vector<Token>& input) {
  for (size_t i = 0; i < input.size(); ++i) {
    if (input[i].get_type() == TokenType::Dice) {
      // Create a new Token with the desired type and value
      input[i] = eval_dice(input[i]);
    }
  }
  return 1;
}

}  // namespace dice_roller::parser
