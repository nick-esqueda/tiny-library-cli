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

    const int id = std::stoi(book_data.at(0));
    const std::string &title = book_data.at(1);
    const std::string &author = book_data.at(2);
    const bool is_borrowed = parse_boolean(book_data.at(3));

    Book book(id, title, author, is_borrowed);
    books.push_back(book);
  }

  file.close();
}

const std::vector<Book> &Library::get_books() const { return books; }
