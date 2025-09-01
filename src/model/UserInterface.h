//
// Created by Nick Esqueda on 8/24/25.
//

#ifndef USERINTERFACE_H
#define USERINTERFACE_H
#include "Library.h"
#include "MenuOption.h"
#include <map>

class UserInterface {
  Library library;
  std::unordered_map<MenuOption, std::function<void()>> handler_map;

  static void prompt_main_menu();

  static MenuOption fetch_option_from_user();

  static void loop_interaction(const std::string &loop_prompt,
                               const std::string &default_response,
                               const std::function<void()> &interaction);

public:
  UserInterface();

  void start();

  static void print_menu();

  void handle_search() const;

  void list_books() const;

  void add_book();

  void borrow_book();

  void return_book();

  void save_and_exit();
};

#endif // USERINTERFACE_H
