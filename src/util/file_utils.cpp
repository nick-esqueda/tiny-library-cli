//
// Created by Nick Esqueda on 8/23/25.
//

#include "file_utils.h"
#include <fstream>
#include <iostream>
#include <sstream>

void write_lines_to_file(const std::vector<std::string> &lines) {
  std::ofstream file("../test.csv");

  if (!file.is_open()) {
    throw std::runtime_error("Error: Could not open file");
  }

  for (const std::string &line : lines) {
    file << line << "\n";
  }

  file.close();
}

void for_each_file_line(const std::function<void(std::string)> &fn) {
  std::ifstream file("../test.csv");

  if (!file.is_open()) {
    throw std::runtime_error("Error: Could not open file");
  }

  std::string line;
  while (std::getline(file, line)) {
    fn(line);
  }

  file.close();
}
