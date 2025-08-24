//
// Created by Nick Esqueda on 8/23/25.
//

#ifndef FILE_UTILS_H
#define FILE_UTILS_H
#include <string>

void read_file();

void append_to_file(const std::string &line);

std::string search_in_file(const std::string &query);

#endif // FILE_UTILS_H
