//
// Created by Nick Esqueda on 8/3/25.
//

#ifndef BOOK_H
#define BOOK_H
#include <string>


class Book {
  std::string m_title;
  std::string m_author;
  bool m_is_borrowed;

public:
  Book();

  Book(const std::string &&m_title, const std::string &&m_author, bool m_is_borrowed);

  void borrow();

  void returnBook();

  [[nodiscard]] bool is_borrowed() const;

  [[nodiscard]] std::string toString() const;
};

#endif //BOOK_H
