#include "DR_Dice.h"

#include <gtest/gtest.h>

TEST(DRDiceTest, DiceRoll100) {
  const int tested_value = 100;
  int       value        = dice_roller::roll_d(tested_value);
  EXPECT_TRUE((value >= 1) && (value <= tested_value));
}

TEST(DRDiceTest, DiceFromString) {
  dice_roller::Dice dice("4d6");
  int               value = dice.roll();
  EXPECT_LE(value, 24);
  EXPECT_GE(value, 4);
}

TEST(DRDiceTest, DiceFromIntVar) {
  const int         test_val_rolls = 4;
  const int         test_val_dice  = 6;
  dice_roller::Dice dice(test_val_rolls, test_val_dice);
  int               value = dice.roll();
  EXPECT_LE(value, 24);
  EXPECT_GE(value, 4);
}

TEST(DRDiceTest, DiceFromInt) {
  dice_roller::Dice dice(4, 6);
  int               value = dice.roll();
  EXPECT_LE(value, 24);
  EXPECT_GE(value, 4);
}

TEST(DRDiceTest, DiceGetString) {
  dice_roller::Dice dice(4, 6);
  EXPECT_EQ(dice.get_string(), "4d6");
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
