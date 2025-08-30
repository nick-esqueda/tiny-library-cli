//
// Created by Nick Esqueda on 8/3/25.
//

#ifndef BOOK_H
#define BOOK_H
#include <string>

class Book {
  bool m_is_borrowed;

public:
  const int m_id;
  const std::string m_title;
  const std::string m_author;

  Book(int id, std::string title, std::string author, bool is_borrowed = false);

  void borrow();

  void return_book();

  [[nodiscard]] bool is_borrowed() const;

  [[nodiscard]] std::string to_string() const;

  [[nodiscard]] std::string to_csv() const;
};

#endif // BOOK_H
