//
// Created by Nick Esqueda on 8/23/25.
//

#include "Library.h"
#include "file_utils.h"
#include "string_utils.h"
#include <iostream>
#include <valarray>

const std::vector<Book> &Library::get_books() const { return books; }

[[nodiscard]] std::optional<Book>
Library::search_by_title(const std::string &query) const {
  for (const Book &book : books) {
    if (book.m_title == query) {
      return book;
    }
  }
  return std::nullopt;
}

[[nodiscard]] std::optional<Book> Library::search_by_id(const int id) const {
  for (const Book &book : books) {
    if (book.m_id == id) {
      return book;
    }
  }
  return std::nullopt;
}

void Library::load_books() {
  for_each_file_line([this](const std::string &line) {
    const std::vector<std::string> book_data = split_string(line);

    const int id = std::stoi(book_data.at(0));
    const std::string &title = book_data.at(1);
    const std::string &author = book_data.at(2);
    const bool is_borrowed = parse_boolean(book_data.at(3));

    books.emplace_back(id, title, author, is_borrowed);
  });
}

void Library::add_book(const std::string &title, const std::string &author) {
  const Book last_book = books.at(books.size() - 1);
  const int id = last_book.m_id + 1;
  books.emplace_back(id, title, author, false);
}
