#include "dictionary.hpp"

#include <utility>

std::optional<std::string> Dictionary::search(const std::string& word) const {
  const auto it = entries_.find(word);
  if (it == entries_.end()) return std::nullopt;
  return it->second;
}

void Dictionary::add(std::string word, std::string definition) {
  if (!entries_.try_emplace(std::move(word), std::move(definition)).second) {
    throw WordExists();
  }
}

void Dictionary::update(const std::string& word, std::string definition) {
  const auto it = entries_.find(word);
  if (it == entries_.end()) throw WordNotFound();
  it->second = std::move(definition);
}

void Dictionary::remove(const std::string& word) {
  if (entries_.erase(word) == 0) throw WordNotFound();
}
