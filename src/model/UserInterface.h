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
