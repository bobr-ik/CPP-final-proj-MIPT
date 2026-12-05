#include "InMemoryItemRepository.h"

std::optional<Item> InMemoryItemRepository::getById(int id) const {
  for (size_t i = 0; i < items_.size(); ++i) {
    if (items_[i].getId() == id) {
      return items_[i];
    }
  }
  return std::nullopt;
}

std::vector<Item> InMemoryItemRepository::getByCategoryId(int category_id) const {
  std::vector<Item> ans;
  for (size_t i = 0; i < items_.size(); ++i) {
    if (items_[i].getCategory() == category_id) {
      ans.push_back(items_[i]);
    }
  }
  return ans;
}

std::vector<Item> InMemoryItemRepository::getAll() const { return items_; }

void InMemoryItemRepository::save(const Item& item) {
  for (size_t i = 0; i < items_.size(); ++i) {
    if (items_[i].getId() == item.getId()) {
      items_[i] = item;
      return;
    }
  }
  items_.push_back(item);
}

void InMemoryItemRepository::remove(int id) {
  for (size_t i = 0; i < items_.size(); ++i) {
    if (items_[i].getId() == id) {
      items_.erase(items_.begin() + i);
      return;
    }
  }
}