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
#include <variant>
#include <vector>

#include "DR_Dice.h"
#include "DR_Token.h"

namespace dice_roller {

class RollString {
  private:  // members variable
    std::string                     m_dice_roll_string;
    std::vector<dice_roller::Token> m_dice_roll_tokens;
    std::vector<dice_roller::Token> m_simplified_dice_roll_tokens;
    int                             m_value;

  public:  // accesors
    void print_roll_string();
    void print_roll_tokens();
    void print_simmplified_roll_tokens();
    void print_value();

  private:  // internal methods
    static void f_rm_spaces(std::string& input);
    static bool f_is_valid_string(const std::string& input);

    static std::vector<dice_roller::Token> f_tokenize(std::string input);

    void f_simplyfy_D_N();                                                      // simplyfy dice to number
    void f_simplyfy_minusN_plusN();                                             // simplyfy minus number to plus and negative number
    bool f_simplyfy_NON_N(std::vector<dice_roller::Token>::iterator iterator);  // simplyfy number opearator number to number (basic math)
    bool f_simplyfy_PNP_N(std::vector<dice_roller::Token>::iterator iterator);  // simplyfy lparenthesis number rparenthesis to number
    bool f_simplyfy_PON_N(std::vector<dice_roller::Token>::iterator iterator);  // simplyfy opearator number to number (signs and numbers)
    bool f_simplyfy_NOP_N(std::vector<dice_roller::Token>::iterator iterator);  // same as above but pattern is reversed
    bool f_simplyfy_NN_N(std::vector<dice_roller::Token>::iterator iterator);   // simplyfy number number to number (implicit multiplication)
    int  f_evaluate();

    // constructors and destructors
  public:
    explicit RollString(std::string& input);
    RollString(RollString&&)                 = default;
    RollString(const RollString&)            = default;
    RollString& operator=(RollString&&)      = default;
    RollString& operator=(const RollString&) = default;
    ~RollString();
};

}  // namespace dice_roller
