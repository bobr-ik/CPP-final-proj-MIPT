#include "InMemoryCategoryRepository.h"

std::optional<Category> InMemoryCategoryRepository::getById(int id) const {
  return InMemoryBaseRepository<Category>::getById(id);
}

std::vector<Category> InMemoryCategoryRepository::getAll() const {
  return InMemoryBaseRepository<Category>::getAll();
}

void InMemoryCategoryRepository::save(const Category& category) {
  InMemoryBaseRepository<Category>::save(category);
}

void InMemoryCategoryRepository::remove(int id) { InMemoryBaseRepository<Category>::remove(id); }