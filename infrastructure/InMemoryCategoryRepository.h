#pragma once

#include "../domain/repository/ICategoryRepository.h"
#include "InMemoryBaseRepository.h"

class InMemoryCategoryRepository : public ICategoryRepository, public InMemoryBaseRepository<Category> {
 public:
  std::optional<Category> getById(int id) const override;
  std::vector<Category> getAll() const override;
  void save(const Category& category) override;
  void remove(int id) override;
};