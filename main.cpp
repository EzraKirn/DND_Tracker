#include <string>

#include "DR_RollString.h"

int main(int argc, char *argv[]) {
  std::string input = argv[1];
  // std::string             input = "-3d6 + 3(-4(5))";
  dice_roller::RollString rollstring(input);
  rollstring.print_roll_string();
  rollstring.print_roll_tokens();
  rollstring.print_value();
  return 0;
}
