#include "DR_Token.h"

dice_roller::Token::Token(const std::string& value) {
  if (value == "+") { m_token_type = TokenType::Plus; }
  if (value == "-") { m_token_type = TokenType::Minus; }
  if (value == "*") { m_token_type = TokenType::Multiply; }
  if (value == "/") { m_token_type = TokenType::Divide; }
  if (value == "(") { m_token_type = TokenType::LeftParen; }
  if (value == ")") { m_token_type = TokenType::RightParen; }
  m_token_value = std::monostate{};
}
dice_roller::Token::Token(const int& value) : m_token_type(TokenType::Number), m_token_value(value) {}
dice_roller::Token::Token(dice_roller::Dice value) : m_token_type(TokenType::Dice), m_token_value(value) {}

[[nodiscard]] std::string dice_roller::Token::token_type_to_string() const {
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
[[nodiscard]] std::string dice_roller::Token::token_value_to_string() const {
  switch (m_token_type) {
    case TokenType::Number    : return std::to_string(std::get<int>(m_token_value));
    case TokenType::Dice      : return std::get<dice_roller::Dice>(m_token_value).get_string();
    case TokenType::Plus      : return "+";
    case TokenType::Minus     : return "-";
    case TokenType::Multiply  : return "*";
    case TokenType::Divide    : return "/";
    case TokenType::LeftParen : return "(";
    case TokenType::RightParen: return ")";
    default                   : return "Unknown";
  }
}
void dice_roller::Token::print() const { std::println("{:<10} {:<10}", token_value_to_string(), token_type_to_string()); }

[[nodiscard]] dice_roller::TokenType  dice_roller::Token::get_type() const { return m_token_type; }
[[nodiscard]] dice_roller::TokenValue dice_roller::Token::get_value() const { return m_token_value; }
