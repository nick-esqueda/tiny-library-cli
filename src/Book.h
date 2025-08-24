//
// Created by Nick Esqueda on 8/3/25.
//

#ifndef BOOK_H
#define BOOK_H
#include <string>

class Book {
  bool m_is_borrowed;

public:
  const std::string m_title;
  const std::string m_author;

  Book(std::string m_title, std::string m_author, bool m_is_borrowed);

  void borrow();

  void return_book();

  [[nodiscard]] bool is_borrowed() const;

  [[nodiscard]] std::string to_string() const;
};

#endif // BOOK_H
