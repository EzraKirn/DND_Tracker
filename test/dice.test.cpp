#include "dice.h"

#include <gtest/gtest.h>

// Test case with the test suite name "ExampleTest" and test name "BasicAssertions"

// TEST(DiceTest, DiceRoll4) {
//   const int tested_value = 4;
//   int       value        = dice_roller::roll_d(tested_value);
//   EXPECT_TRUE((value >= 1) && (value <= tested_value));
// }
//
// TEST(DiceTest, DiceRoll6) {
//   const int tested_value = 6;
//   int       value        = dice_roller::roll_d(tested_value);
//   EXPECT_TRUE((value >= 1) && (value <= tested_value));
// }
//
// TEST(DiceTest, DiceRoll8) {
//   const int tested_value = 8;
//   int       value        = dice_roller::roll_d(tested_value);
//   EXPECT_TRUE((value >= 1) && (value <= tested_value));
// }
//
// TEST(DiceTest, DiceRoll10) {
//   const int tested_value = 10;
//   int       value        = dice_roller::roll_d(tested_value);
//   EXPECT_TRUE((value >= 1) && (value <= tested_value));
// }
//
// TEST(DiceTest, DiceRoll12) {
//   const int tested_value = 12;
//   int       value        = dice_roller::roll_d(tested_value);
//   EXPECT_TRUE((value >= 1) && (value <= tested_value));
// }
//
// TEST(DiceTest, DiceRoll20) {
//   const int tested_value = 20;
//   int       value        = dice_roller::roll_d(tested_value);
//   EXPECT_TRUE((value >= 1) && (value <= tested_value));
// }
//
TEST(DiceTest, DiceRoll100) {
  const int tested_value = 100;
  int       value        = dice_roller::roll_d(tested_value);
  EXPECT_TRUE((value >= 1) && (value <= tested_value));
}

TEST(DiceTest, DiceFromString) {
  dice_roller::Dice dice("4d6");
  int               value = dice.roll();
  EXPECT_LE(value, 24);
  EXPECT_GE(value, 4);
}

TEST(DiceTest, DiceFromIntVar) {
  const int         test_val_rolls = 4;
  const int         test_val_dice  = 6;
  dice_roller::Dice dice(test_val_rolls, test_val_dice);
  int               value = dice.roll();
  EXPECT_LE(value, 24);
  EXPECT_GE(value, 4);
}

TEST(DiceTest, DiceFromInt) {
  dice_roller::Dice dice(4, 6);
  int               value = dice.roll();
  EXPECT_LE(value, 24);
  EXPECT_GE(value, 4);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
