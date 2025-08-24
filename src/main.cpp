#include "file_utils.h"

#include <sstream>

/* CLI APPLICATION PURPOSE
 *
 * simulate a library checkout system
 * MVP: CLI user is the only one using the library
 *
 * books
 * - has book metadata
 *
 * library
 * - holds a collection of books (with book quantity)
 * - can search for a book
 * - can borrow/return books from the library
 *
 * book/library data will be read from a file
 *
 * INTERFACE:
 * CLI loop with options
 *
 * FILE STORAGE FORMAT:
 * library needs to hold a bunch of books, some will be checked out some not
 * very simple - user can see if books are checkout out or in. can check out
 * books at will need a way to check in books too can literally just store books
 * in each row also need functionality to add a book csv or text file?
 *
 * title,author,is_borrowed
 * something,name,true
 *
 * have to read state from that file to present it to user
 */

int main() {
  // write_to_file();
  search_in_file("harry");
  return 0;
}
