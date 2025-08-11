#include "DR_RollString.h"

#include <algorithm>
#include <cstdio>
#include <print>
#include <string>

#include "DR_Token.h"

void dice_roller::RollString::print_roll_string() {
  std::println("Roll string: {}", m_dice_roll_string);
}

void dice_roller::RollString::print_roll_tokens() {
  std::println("Tokens");
  for (dice_roller::Token tkn : m_dice_roll_tokens) {
    tkn.print();
  }
}

void dice_roller::RollString::print_simmplified_roll_tokens() {
  std::println("Simplified tokens");
  for (dice_roller::Token tkn : m_simplified_dice_roll_tokens) {
    tkn.print();
  }
}

void dice_roller::RollString::print_value() {
  std::println("Roll value: {}", m_value);
}

void dice_roller::RollString::f_rm_spaces(std::string &input) {
  // remove spaces
  input.erase(std::remove_if(input.begin(), input.end(), ::isspace), input.end());
}

bool dice_roller::RollString::f_is_valid_string(const std::string &input) {
  // find first character not in allowed; if none, returns std::string::npos
  const std::string allowed = "1234567890d+-*/()";
  if (input.find_first_not_of(allowed) != std::string::npos) {
    return false;
  }

  // find if there is same number of '(' and ')'
  if (std::count(input.begin(), input.end(), '(') != std::count(input.begin(), input.end(), ')')) {
    return false;
  }
  return true;
}

std::vector<dice_roller::Token> dice_roller::RollString::f_tokenize(std::string input) {
  const std::string  delimiters = "-+/*()";
  std::vector<Token> tokens;
  while (!input.empty()) {
    // Operator token
    if (delimiters.find(input.front()) != std::string::npos) {
      // locates delimeters and trun them direclty operator tokens
      tokens.emplace_back(input.substr(0, 1));
      input.erase(0, 1);
    }

    // number or dice token
    else {
      size_t      next_op_pos = input.find_first_of(delimiters);
      std::string tkn         = input.substr(0, next_op_pos);

      // NUmber token
      if (tkn.find('d') == std::string::npos) {
        tokens.emplace_back(std::stoi(tkn));
      }

      // dice token
      else {
        tokens.emplace_back(dice_roller::Dice(tkn));
      }
      input.erase(0, next_op_pos);
    }
  }

  return tokens;
}

void dice_roller::RollString::f_simplyfy_D_N() {
  for (dice_roller::Token &tkn : m_simplified_dice_roll_tokens) {
    if (tkn.get_type() == dice_roller::TokenType::Dice) {
      tkn = dice_roller::Token(std::get<dice_roller::Dice>(tkn.get_value()).roll());
    }
  }
  print_simmplified_roll_tokens();
}

void dice_roller::RollString::f_simplyfy_minusN_plusN() {
  // change all MinusNumber patterns into Plus(-1)*Number
  for (auto iterator = m_simplified_dice_roll_tokens.begin(); iterator != m_simplified_dice_roll_tokens.end() - 1; iterator++) {
    if (iterator->get_type() == TokenType::Minus && (iterator + 1)->get_type() == TokenType::Number) {
      *iterator       = dice_roller::Token("+");
      *(iterator + 1) = dice_roller::Token(-1 * std::get<int>((iterator + 1)->get_value()));
    }
  }
  // check if first 2 elements in m_simplified_dice_roll_tokens is PlusNumber pattern and remove Plus
  if (m_simplified_dice_roll_tokens[0].get_type() == dice_roller::TokenType::Plus &&
      m_simplified_dice_roll_tokens[1].get_type() == dice_roller::TokenType::Number) {
    m_simplified_dice_roll_tokens.erase(m_simplified_dice_roll_tokens.begin());
  }
  print_simmplified_roll_tokens();
}

bool dice_roller::RollString::f_simplyfy_NON_N(std::vector<dice_roller::Token>::iterator iterator) {
  if (iterator->get_type() == TokenType::Number &&
      ((iterator + 1)->get_type() == TokenType::Plus ||
       (iterator + 1)->get_type() == TokenType::Minus ||
       (iterator + 1)->get_type() == TokenType::Multiply ||
       (iterator + 1)->get_type() == TokenType::Divide) &&
      (iterator + 2)->get_type() == TokenType::Number) {
    int lhs    = std::get<int>((iterator)->get_value());
    int rhs    = std::get<int>((iterator + 2)->get_value());
    int result = 0;

    switch ((iterator + 1)->get_type()) {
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
    *iterator = dice_roller::Token(result);
    m_simplified_dice_roll_tokens.erase(iterator + 1);
    iterator = m_simplified_dice_roll_tokens.erase(iterator + 1);
    print_simmplified_roll_tokens();
    return true;
  }
  return false;
}  // simplyfy number opearator number to number (basic math)

bool dice_roller::RollString::f_simplyfy_PNP_N(std::vector<dice_roller::Token>::iterator iterator) {
  if (iterator->get_type() == TokenType::LeftParen &&
      (iterator + 1)->get_type() == TokenType::Number &&
      (iterator + 2)->get_type() == TokenType::RightParen) {
    m_simplified_dice_roll_tokens.erase(iterator);
    iterator = m_simplified_dice_roll_tokens.erase(iterator + 2);
    print_simmplified_roll_tokens();
    return true;
  }
  return false;
}

bool dice_roller::RollString::f_simplyfy_PON_N(std::vector<dice_roller::Token>::iterator iterator) {
  if (iterator->get_type() == TokenType::LeftParen &&
      (iterator + 1)->get_type() == TokenType::Plus &&
      (iterator + 2)->get_type() == TokenType::Number) {
    iterator = m_simplified_dice_roll_tokens.erase(iterator + 1);
    print_simmplified_roll_tokens();
    return true;
  }
  return false;
}

bool dice_roller::RollString::f_simplyfy_NOP_N(std::vector<dice_roller::Token>::iterator iterator) {
  if (iterator->get_type() == TokenType::Number &&
      (iterator + 1)->get_type() == TokenType::Plus &&
      (iterator + 2)->get_type() == TokenType::RightParen) {
    iterator = m_simplified_dice_roll_tokens.erase(iterator + 1);
    print_simmplified_roll_tokens();
    return true;
  }
  return false;
}

bool dice_roller::RollString::f_simplyfy_NN_N(std::vector<dice_roller::Token>::iterator iterator) {
  if (iterator->get_type() == TokenType::Number &&
      (iterator + 1)->get_type() == TokenType::Number) {
    *iterator = dice_roller::Token(std::get<int>(iterator->get_value()) * std::get<int>((iterator + 1)->get_value()));
    iterator  = m_simplified_dice_roll_tokens.erase(iterator + 1);
    print_simmplified_roll_tokens();
    return true;
  }
  return false;
}

int dice_roller::RollString::f_evaluate() {
  print_roll_tokens();
  f_simplyfy_D_N();
  f_simplyfy_minusN_plusN();

  while (m_simplified_dice_roll_tokens.size() != 1) {
    for (auto it = m_simplified_dice_roll_tokens.begin(); it != m_simplified_dice_roll_tokens.end(); it++) {
      if (
          f_simplyfy_PON_N(it) ||
          f_simplyfy_NOP_N(it) ||
          f_simplyfy_NON_N(it) ||
          f_simplyfy_NN_N(it) ||
          f_simplyfy_PNP_N(it)) {
        continue;
      }
    }
  }
  return std::get<int>(m_simplified_dice_roll_tokens[0].get_value());
}

dice_roller::RollString::RollString(std::string &input) {
  f_rm_spaces(input);
  if (f_is_valid_string(input)) {
    m_dice_roll_string = input;
  } else {
    throw std::invalid_argument("Invalid characters in input string");
  }
  m_dice_roll_tokens            = f_tokenize(input);
  m_simplified_dice_roll_tokens = m_dice_roll_tokens;
  m_value                       = f_evaluate();
}

dice_roller::RollString::~RollString() = default;
