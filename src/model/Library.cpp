//
// Created by Nick Esqueda on 8/23/25.
//

#include "Library.h"
#include "../util/file_utils.h"
#include "../util/string_utils.h"
#include "Book.h"
#include "BorrowStatus.h"
#include "ReturnStatus.h"

#include <iostream>
#include <valarray>

const std::vector<Book> &Library::get_books() const { return books; }

[[nodiscard]] std::optional<Book>
Library::search_by_title(const std::string &query) const {
  const auto books_it = std::ranges::find_if(
      books, [query](const Book &book) { return book.m_title == query; });

  if (books_it == books.end()) {
    return std::nullopt;
  }
  return *books_it;
}

[[nodiscard]] std::vector<Book>::iterator Library::search_by_id(const int id) {
  return std::ranges::find_if(
      books, [id](const Book &book) { return book.m_id == id; });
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

void Library::save_books() {
  std::vector<std::string> book_csvs(books.size());
  std::ranges::transform(books, book_csvs.begin(),
                         [](const Book &book) { return book.to_csv(); });
  write_lines_to_file(book_csvs);
}

void Library::add_book(const std::string &title, const std::string &author) {
  const Book last_book = books.at(books.size() - 1);
  const int id = last_book.m_id + 1;
  books.emplace_back(id, title, author, false);
}

BorrowStatus Library::borrow_book(const int id) {
  const auto book_iter = search_by_id(id);

  if (book_iter == books.end()) {
    return BorrowStatus::NOT_FOUND;
  }
  if (book_iter->is_borrowed()) {
    return BorrowStatus::NOT_AVAILABLE;
  }

  try {
    book_iter->borrow();
  } catch (std::runtime_error &e) {
    return BorrowStatus::NOT_AVAILABLE;
  }

  return BorrowStatus::SUCCESS;
}

ReturnStatus Library::return_book(const int id) {
  const auto book_iter = search_by_id(id);

  if (book_iter == books.end()) {
    return ReturnStatus::NOT_FOUND;
  }
  if (!book_iter->is_borrowed()) {
    return ReturnStatus::ALREADY_RETURNED;
  }

  try {
    book_iter->return_book();
  } catch (std::runtime_error &e) {
    return ReturnStatus::ALREADY_RETURNED;
  }

  return ReturnStatus::SUCCESS;
}
