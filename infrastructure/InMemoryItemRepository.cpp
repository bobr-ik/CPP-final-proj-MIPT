#include "InMemoryItemRepository.h"

std::optional<Item> InMemoryItemRepository::getById(int id) const {
  return InMemoryBaseRepository<Item>::getById(id);
}

std::vector<Item> InMemoryItemRepository::getAll() const {
  return InMemoryBaseRepository<Item>::getAll();
}

void InMemoryItemRepository::save(const Item& item) {
  InMemoryBaseRepository<Item>::save(item);
}

void InMemoryItemRepository::remove(int id) { InMemoryBaseRepository<Item>::remove(id); }

std::vector<Item> InMemoryItemRepository::getByCategoryId(int category_id) const {
  std::vector<Item> ans;
  for (size_t i = 0; i < storage_.size(); ++i) {
    if (storage_[i].getCategory() == category_id) {
      ans.push_back(storage_[i]);
    }
  }
  return ans;
}

