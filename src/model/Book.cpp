//
// Created by Nick Esqueda on 8/3/25.
//

#include "Book.h"

#include <format>

Book::Book(const int id, const std::string title, const std::string author,
           const bool is_borrowed)
    : m_is_borrowed(is_borrowed), m_id(id), m_title(title), m_author(author) {}

bool Book::is_borrowed() const { return m_is_borrowed; }

void Book::borrow() {
  if (m_is_borrowed) {
    throw std::runtime_error("Cannot borrow book: book is already borrowed");
  }
  m_is_borrowed = true;
}

void Book::return_book() {
  if (!m_is_borrowed) {
    throw std::runtime_error("Cannot return book: book was already returned");
  }
  m_is_borrowed = false;
}

std::string Book::to_string() const {
  return std::format("Book(id={}, title='{}', author='{}', is_borrowed={})",
                     m_id, m_title, m_author, m_is_borrowed);
}

std::string Book::to_csv() const {
  return std::format("{},{},{},{}", m_id, m_title, m_author, m_is_borrowed);
}
