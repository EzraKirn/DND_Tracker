#include "DR_Token.h"

#include <gtest/gtest.h>

#include <string>

#include "DR_Dice.h"

// Test case with the test suite name "ExampleTest" and test name "BasicAssertions"

TEST(DRTokenTest, OperatorToken) {
  std::string        tkn_input = "*";
  dice_roller::Token tkn(tkn_input);
  EXPECT_EQ(tkn.get_type(), dice_roller::TokenType::Multiply);
  // EXPECT_EQ(tkn.get_value(), std::monostate{});
}

TEST(DRTokenTest, NumberToken) {
  int                tkn_input = 1;
  dice_roller::Token tkn(tkn_input);
  EXPECT_EQ(tkn.get_type(), dice_roller::TokenType::Number);
  // EXPECT_EQ(tkn.get_value(), tkn_input);
}

TEST(DRTokenTest, DiceToken) {
  dice_roller::Dice  tkn_input(4, 6);
  dice_roller::Token tkn(tkn_input);
  EXPECT_EQ(tkn.get_type(), dice_roller::TokenType::Dice);
  // EXPECT_EQ(tkn.get_value(), tkn_input);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
