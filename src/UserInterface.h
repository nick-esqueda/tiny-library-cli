//
// Created by Nick Esqueda on 8/24/25.
//

#ifndef USERINTERFACE_H
#define USERINTERFACE_H
#include "Library.h"

class UserInterface {
  Library library;

public:
  void start();

  static void print_menu();

  void handle_search() const;

  void list_books() const;

  void add_book();
};

#endif // USERINTERFACE_H
