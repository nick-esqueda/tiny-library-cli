//
// Created by Nick Esqueda on 8/23/25.
//

#ifndef STRING_UTILS_H
#define STRING_UTILS_H
#include <vector>

std::vector<std::string> split_string(const std::string &str,
                                      char delimiter = ',');

bool parse_boolean(const std::string &str);

#endif // STRING_UTILS_H
