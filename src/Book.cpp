//
// Created by Nick Esqueda on 8/3/25.
//

#include "Book.h"

/* Book spec
 *
 * book should have:
 * -
 *
 */

Book::Book() : m_title("Unknown"), m_author("Unknown Author"), m_is_borrowed(false) {
}

Book::Book(const std::string &&m_title, const std::string &&m_author, const bool m_is_borrowed)
  : m_title(m_title), m_author(m_author), m_is_borrowed(m_is_borrowed) {
}

bool Book::is_borrowed() const {
  return m_is_borrowed;
}

void Book::borrow() {
  if (m_is_borrowed) {
    throw std::runtime_error("Cannot borrow book: book is already borrowed");
  }
  m_is_borrowed = true;
}

void Book::returnBook() {
  if (!m_is_borrowed) {
    throw std::runtime_error("Cannot return book: book was already returned");
  }
  m_is_borrowed = false;
}

std::string Book::toString() const {
  return "Book(title='" + m_title
         + "', author='" + m_author
         + "', is_borrowed=" + std::to_string(m_is_borrowed)
         + ")";
}
