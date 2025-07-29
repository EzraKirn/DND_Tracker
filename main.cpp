#include <print>
#include <string>
#include <vector>

#include "dice_roller/parser.h"
int main(int argc, char* argv[]) {
  std::string input_test(argv[1]);
  std::println("You inputed: {}", input_test);

  std::vector<dice_roller::parser::Token> tokens = dice_roller::parser::tokenize(input_test);

  std::println("Printing tokens:");
  for (const dice_roller::parser::Token& token : tokens) {
    token.print();
    // if (token.get_type() == dice_roller::parser::TokenType::Dice) {
    //   std::println("Rolled {}", dice_roller::parser::eval_dice(token));
    // }
  }

  std::println("Evaluating");
  dice_roller::parser::eval_tokens(tokens);

  std::println("Printing tokens:");
  for (const dice_roller::parser::Token& token : tokens) {
    token.print();
  }

  std::println("Sympiyfying");
  dice_roller::parser::symplyfy_tokens(tokens);

  std::println("Printing tokens:");
  for (const dice_roller::parser::Token& token : tokens) {
    token.print();
  }
  return 0;
}
