//
// Created by Nick Esqueda on 8/23/25.
//

#include "string_utils.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

std::vector<std::string> split_string(const std::string &str,
                                      const char delimiter) {
  std::vector<std::string> parts;
  std::stringstream stream(str);
  std::string part;

  while (std::getline(stream, part, delimiter)) {
    parts.push_back(part);
  }
  return parts;
}

bool parse_boolean(const std::string &str) {
  if (str.starts_with("y") || str.starts_with("Y")) {
    return true;
  }
  if (str.starts_with("n") || str.starts_with("N")) {
    return false;
  }
  std::istringstream string_stream(str);
  bool b;
  string_stream >> std::boolalpha >> b;
  return b;
}
