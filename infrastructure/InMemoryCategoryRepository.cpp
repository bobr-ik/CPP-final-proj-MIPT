#include "InMemoryCategoryRepository.h"

std::optional<Category> InMemoryCategoryRepository::getById(int id) const {
  for (size_t i = 0; i < categories_.size(); ++i) {
    if (categories_[i].getId() == id) {
      return categories_[i];
    }
  }
  return std::nullopt;
}

std::vector<Category> InMemoryCategoryRepository::getAll() const { return categories_; }

void InMemoryCategoryRepository::save(const Category& category) {
  for (size_t i = 0; i < categories_.size(); ++i) {
    if (categories_[i].getId() == category.getId()) {
      categories_[i] = category;
      return;
    }
  }
  categories_.push_back(category);
}

void InMemoryCategoryRepository::remove(int id) {
  for (size_t i = 0; i < categories_.size(); ++i) {
    if (categories_[i].getId() == id) {
      categories_.erase(categories_.begin() + i);
      return;
    }
  }
}