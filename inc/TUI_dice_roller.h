#ifndef DICE_ROLLER_TUI_H
#define DICE_ROLLER_TUI_H

#include <ftxui/component/component.hpp>
#include <ftxui/component/component_base.hpp>
#include <ftxui/component/component_options.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <string>
#include <vector>

ftxui::ButtonOption FlatFocusStyle() {
  auto option      = ftxui::ButtonOption::Simple();
  option.transform = [](const ftxui::EntryState& s) {
    ftxui::Element element = ftxui::text(s.label);
    if (s.focused) {
      element |= ftxui::inverted;  // Or bold if you prefer
    }
    return element | ftxui::center;
  };
  return option;
}

inline void TUI() {
  ftxui::ScreenInteractive screen = ftxui::ScreenInteractive::Fullscreen();

  auto greetings                  = ftxui::text("Hello");
  auto top_menu_labels            = std::vector<std::string>{"Dice roller", "Characters", "Combat", "References", "Notes"};
  int  top_menu_selected          = 0;
  auto top_menu                   = ftxui::Toggle(&top_menu_labels, &top_menu_selected);
  auto close_button               = ftxui::Button("X", screen.ExitLoopClosure(), FlatFocusStyle());
  auto menu_line                  = ftxui::Container::Horizontal({top_menu, close_button});

  // Compose header as usual
  auto header                     = ftxui::Renderer(menu_line, [&] {
    return ftxui::vbox(
        {greetings,
         ftxui::separator(),
         ftxui::hbox({
             top_menu->Render(),
             ftxui::filler(),
             close_button->Render(),
         })});
  });

  std::vector<std::string> tab_1_entries{
      "Forest",
      "Water",
      "I don't know",
  };
  int tab_1_selected = 0;

  std::vector<std::string> tab_2_entries{
      "Hello",
      "Hi",
      "Hay",
  };
  int tab_2_selected = 0;

  std::vector<std::string> tab_3_entries{
      "Table",
      "Nothing",
      "Is",
      "Empty",
  };
  int tab_3_selected = 0;

  auto tab_container = ftxui::Container::Tab(
      {
          ftxui::Radiobox(&tab_1_entries, &tab_1_selected),
          ftxui::Radiobox(&tab_2_entries, &tab_2_selected),
          ftxui::Radiobox(&tab_3_entries, &tab_3_selected),
      },
      &top_menu_selected);

  auto ui          = ftxui::Container::Vertical({header, tab_container});
  //
  // --- Final UI rendering
  auto ui_renderer = ftxui::Renderer(ui, [&] {
    return ftxui::vbox({
               header->Render(),
               ftxui::separator(),
               tab_container->Render(),
           }) |
           ftxui::border | ftxui::flex;
  });
  screen.Loop(ui_renderer);
}

#endif  // DICE_ROLLER_TUI_H
