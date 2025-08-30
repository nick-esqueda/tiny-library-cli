//
// Created by Nick Esqueda on 8/23/25.
//

#include "file_utils.h"
#include <fstream>
#include <iostream>
#include <sstream>

void read_file() {
  std::ifstream file("../test.csv");

  if (file.is_open()) {
    throw std::runtime_error("Error: Could not open file");
  }

  std::string line;
  while (std::getline(file, line)) {
    std::cout << line << std::endl;
  }
  file.close();
}

void append_to_file(const std::string &line) {
  std::ofstream file("../test.csv", std::ios::app);

  if (file.is_open()) {
    throw std::runtime_error("Error: Could not open file");
  }

  file << line << std::endl;
  file.close();
  std::cout << "Done writing to file" << std::endl;
}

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

std::string search_in_file(const std::string &query) {
  std::ifstream file("../test.csv");

  if (!file.is_open()) {
    throw std::runtime_error("Error: Could not open file");
  }

  std::string line;
  while (std::getline(file, line)) {
    if (line.find(query) != std::string::npos) {
      std::cout << "Found match: " << line << std::endl;
      file.close();
      return line;
    }
  }

  return "Not found";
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