#pragma once

#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>

struct WordExists : std::runtime_error {
  WordExists() : std::runtime_error("word already exists") {}
};

struct WordNotFound : std::runtime_error {
  WordNotFound() : std::runtime_error("word not found") {}
};

class Dictionary {
 public:
  std::optional<std::string> search(const std::string& word) const;
  void add(std::string word, std::string definition);
  void update(const std::string& word, std::string definition);
  void remove(const std::string& word);

 private:
  std::unordered_map<std::string, std::string> entries_;
};
