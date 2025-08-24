//
// Created by Nick Esqueda on 8/23/25.
//

#include "Library.h"

#include "string_utils.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <valarray>

[[nodiscard]] std::optional<Book>
Library::search_by_title(const std::string &query) const {
  for (const Book &book : books) {
    if (book.m_title == query) {
      return book;
    }
  }
  return std::nullopt;
}

void Library::load_books() {
  std::ifstream file("../test.csv");

  if (!file.is_open()) {
    throw std::runtime_error("Error: Could not open file");
  }

  std::string line;
  while (std::getline(file, line)) {
    std::vector<std::string> book_data = split_string(line);
    Book book(book_data.at(0), book_data.at(1), parse_boolean(book_data[2]));
    books.push_back(book);
  }

  file.close();
}

void Library::list_books() const {
  for (const Book &book : books) {
    std::cout << book.to_string() << std::endl;
  }
}
