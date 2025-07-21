#ifndef Stats_H
#define Stats_H

#include <string>
#include <utility>
#include <vector>

namespace stats {

const std::vector<std::string> abilities_list = {
    {"STR"},
    {"DEX"},
    {"CON"},
    {"INT"},
    {"WIS"},
    {"CHA"},
};

const std::vector<std::pair<std::string, std::string>> stills_list = {
    {"Athletics", "STR"},
    {"Acrobatics", "DEX"},
    {"Sleight of Hand", "DEX"},
    {"Stealth", "DEX"},
    {"Arcana", "INT"},
    {"History", "INT"},
    {"Investigation", "INT"},
    {"Nature", "INT"},
    {"Religion", "INT"},
    {"Animal Handling", "WIS"},
    {"Insight", "WIS"},
    {"Medicine", "WIS"},
    {"Perception", "WIS"},
    {"Survival", "WIS"},
    {"Deception", "CHA"},
    {"Intimidation", "CHA"},
    {"Performance", "CHA"},
    {"Persuasion", "CHA"},
};

struct modifier {
    std::string target;
    std::string target_name;
    int         mod;
    std::string coment;
};

class ability {
  private:
    int  score{10};
    bool save{false};

  public:
    ability()                           = default;
    ability(const ability &)            = default;
    ability(ability &&)                 = delete;
    ability &operator=(const ability &) = default;
    ability &operator=(ability &&)      = delete;
    ~ability()                          = default;

    void toggle_save();
    void set_score(int score);

    [[nodiscard]] bool get_save() const;
    [[nodiscard]] int  get_score() const;
    [[nodiscard]] int  get_ability_mod();
    [[nodiscard]] int  get_ability_save_mod(int prof_bonus);
};

class skill {
  private:
    ability    *parent_ability = nullptr;
    std::string parent_ability_name;
    bool        prof{false};
    bool        expr{false};

  public:
    explicit skill(std::string parent_ability_name, ability *parent_ability) : parent_ability_name(std::move(parent_ability_name)), parent_ability(parent_ability) {}
    skill()                         = default;
    skill(const skill &)            = default;
    skill(skill &&)                 = default;
    skill &operator=(const skill &) = default;
    skill &operator=(skill &&)      = default;
    ~skill()                        = default;

    void toggle_prof();
    void toggle_expr();

    [[nodiscard]] std::string get_parent_ability_name();
    [[nodiscard]] bool        get_prof() const;
    [[nodiscard]] bool        get_expr() const;
    [[nodiscard]] int         get_skill_bomus(int prof_bonus);
};

}  // namespace stats
#endif
