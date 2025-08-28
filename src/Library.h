//
// Created by Nick Esqueda on 8/23/25.
//

#ifndef LIBRARY_H
#define LIBRARY_H
#include "Book.h"

#include <fstream>

#include <vector>

class Library {
  std::vector<Book> books;

public:
  [[nodiscard]] std::optional<Book>
  search_by_title(const std::string &query) const;

  [[nodiscard]] std::optional<Book> search_by_id(int id) const;

  void load_books();

  [[nodiscard]] const std::vector<Book> &get_books() const;

  void add_book(const std::string &title, const std::string &author);
};

#endif // LIBRARY_H
