//
// Created by Nick Esqueda on 8/24/25.
//

#include "UserInterface.h"

#include "string_utils.h"

#include <iostream>

void UserInterface::start() {
  library.load_books();
  int option;

  while (true) {
    print_menu();
    std::cout << "\nEnter a menu option: ";
    std::cin >> option;
    std::cin.ignore();

    switch (option) {
    case 1:
      handle_search();
      break;
    case 2:
      list_books();
      break;
    case 3:
      break;
    case 4:
      break;
    case 5:
      add_book();
      break;
    case 6:
      std::cout << "Goodbye!\n";
      return;
    default:
      std::cout << "Please choose a valid option.\n";
    }
  }
}

void initiate_main_menu() {
  std::cout << "\nPress enter for main menu...";
  std::string _;
  std::getline(std::cin, _);
}

void UserInterface::print_menu() {
  std::cout << "\nMain menu:\n";
  std::cout << "1. Search books by title" << std::endl;
  std::cout << "2. See all books" << std::endl;
  std::cout << "3. Borrow book" << std::endl;
  std::cout << "4. Return book" << std::endl;
  std::cout << "5. Add book to library" << std::endl;
  std::cout << "6. Exit" << std::endl;
}

void UserInterface::handle_search() const {
  bool retry(true);

  while (retry) {
    std::string query;
    std::cout << "Enter a title to search: ";
    std::getline(std::cin, query);

    const auto book = library.search_by_title(query);

    if (book.has_value()) {
      std::cout << "Found book: ";
      std::cout << book->to_string() << std::endl;
    } else {
      std::string response;
      std::cout << "Couldn't find '" << query << "'. Search again? (Y/n): ";
      std::getline(std::cin, response);

      response = response.empty() ? "y" : response; // Default to "y"
      retry = parse_boolean(response);
    }
  }

  initiate_main_menu();
}

void UserInterface::list_books() const {
  std::cout << "\n#### Library Books ####\n";
  for (const Book &book : library.get_books()) {
    std::cout << book.to_string() << std::endl;
  }
  std::cout << "#######################\n";
  initiate_main_menu();
}

void UserInterface::add_book() {
  std::cout << "\n#### Add a Book ####\n";
  std::cout << "Please enter the following book details to add it to the "
               "library.\n\n";

  bool add_more = true;
  while (add_more) {
    std::string title;
    std::cout << "Title: ";
    std::getline(std::cin, title);

    std::string author;
    std::cout << "Author: ";
    std::getline(std::cin, author);

    library.add_book(title, author);

    std::cout << "\nBook added successfully!\n";
    std::cout << "\nAdd another one? (y/N): ";

    std::string response;
    std::getline(std::cin, response);
    response = response.empty() ? "n" : response; // Default to "n"

    add_more = parse_boolean(response);
  }

  std::cout << "\n####################\n";
  initiate_main_menu();
}
