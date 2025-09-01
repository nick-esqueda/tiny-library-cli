//
// Created by Nick Esqueda on 8/23/25.
//

#ifndef LIBRARY_H
#define LIBRARY_H
#include "Book.h"
#include "BorrowStatus.h"
#include "ReturnStatus.h"

#include <fstream>

#include <vector>

class Library {
  std::vector<Book> books;

  [[nodiscard]] std::vector<Book>::iterator search_by_id(int id);

public:
  [[nodiscard]] std::optional<Book>
  search_by_title(const std::string &query) const;

  void load_books();

  [[nodiscard]] const std::vector<Book> &get_books() const;

  void add_book(const std::string &title, const std::string &author);

  BorrowStatus borrow_book(int id);

  ReturnStatus return_book(int id);

  void save_books();
};

#endif // LIBRARY_H
