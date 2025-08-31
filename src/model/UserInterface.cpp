//
// Created by Nick Esqueda on 8/24/25.
//

#include "UserInterface.h"
#include "../util/string_utils.h"
#include "MenuOption.h"
#include <iostream>

UserInterface::UserInterface() {
  handler_map.emplace(MenuOption::SEARCH,
                      std::function([this] { handle_search(); }));
  handler_map.emplace(MenuOption::LIST_BOOKS,
                      std::function([this] { list_books(); }));
  handler_map.emplace(MenuOption::BORROW_BOOK,
                      std::function([this] { borrow_book(); }));
  handler_map.emplace(MenuOption::RETURN_BOOK,
                      std::function([this] { return_book(); }));
  handler_map.emplace(MenuOption::ADD_BOOK,
                      std::function([this] { add_book(); }));
  handler_map.emplace(MenuOption::EXIT, std::function([this] { save_and_exit(); }));
}

void prompt_main_menu() {
  std::cout << "\nPress enter for main menu...";
  std::string _;
  std::getline(std::cin, _);
}

MenuOption fetch_menu_option_input() {
  int choice;
  std::cin >> choice;
  std::cin.ignore();
  const auto option = static_cast<MenuOption>(choice);
  return option;
}

void UserInterface::start() {
  library.load_books();
  MenuOption option;

  while (option != MenuOption::EXIT) {
    print_menu();

    std::cout << "\nEnter a menu option: ";
    option = fetch_menu_option_input();

    try {
      handler_map.at(option)();
    } catch (const std::out_of_range &e) {
      std::cout << "Please choose a valid option.\n";
    }
  }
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

  prompt_main_menu();
}

void UserInterface::list_books() const {
  std::cout << "\n#### Library Books ####\n";
  for (const Book &book : library.get_books()) {
    std::cout << book.to_string() << std::endl;
  }
  std::cout << "#######################\n";
  prompt_main_menu();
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
  prompt_main_menu();
}

void UserInterface::borrow_book() {
  std::cout << "\n#### Borrow a Book ####\n";
  std::cout << "Make sure you have a book ID with you!\n";

  bool borrow_more = true;
  while (borrow_more) {
    std::cout << "\nEnter book ID: ";
    std::string id_str;
    std::getline(std::cin, id_str);
    const int id = std::stoi(id_str);

    const BorrowStatus borrow_status = library.borrow_book(id);

    switch (borrow_status) {
    case BorrowStatus::SUCCESS:
      std::cout << "\nBook borrowed successfully - happy reading!\n";
      std::cout << "\nBorrow another book? (Y/n): ";
      break;
    case BorrowStatus::NOT_AVAILABLE:
      std::cout << "\nThat book is borrowed already. Sorry!\n";
      std::cout << "\nBorrow a different book? (Y/n): ";
      break;
    case BorrowStatus::NOT_FOUND:
      std::cout << "\nThat ID doesn't match any book.\n";
      std::cout << "\nTry a different ID? (Y/n): ";
      break;
    }

    std::string response;
    std::getline(std::cin, response);
    response = response.empty() ? "y" : response; // Default to "y"

    borrow_more = parse_boolean(response);
  }

  std::cout << "\n#######################\n";
  prompt_main_menu();
}

void UserInterface::return_book() {
  std::cout << "\n#### Return a Book ####\n";
  std::cout << "Make sure you have a book ID with you!\n";

  bool return_more = true;
  while (return_more) {
    std::cout << "\nEnter book ID: ";
    std::string id_str;
    std::getline(std::cin, id_str);
    const int id = std::stoi(id_str);

    const ReturnStatus return_status = library.return_book(id);

    switch (return_status) {
    case ReturnStatus::SUCCESS:
      std::cout << "\nBook returned successfully - thank you!\n";
      std::cout << "\nReturn another book? (Y/n): ";
      break;
    case ReturnStatus::ALREADY_RETURNED:
      std::cout << "\nThat book was already returned.\n";
      std::cout << "\nReturn a different book? (Y/n): ";
      break;
    case ReturnStatus::NOT_FOUND:
      std::cout << "\nThat ID doesn't match any book.\n";
      std::cout << "\nTry a different ID? (Y/n): ";
      break;
    }

    std::string response;
    std::getline(std::cin, response);
    response = response.empty() ? "y" : response; // Default to "y"

    return_more = parse_boolean(response);
  }

  std::cout << "\n#######################\n";
  prompt_main_menu();
}

void UserInterface::save_and_exit() {
  library.save_books();
  std::cout << "Goodbye!\n";
}
