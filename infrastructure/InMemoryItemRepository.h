#pragma once

#include "../domain/repository/IItemRepository.h"
#include "InMemoryBaseRepository.h"

class InMemoryItemRepository : public IItemRepository, public InMemoryBaseRepository<Item> {
 public:
  std::optional<Item> getById(int id) const override;
  std::vector<Item> getByCategoryId(int category_id) const override;
  std::vector<Item> getAll() const override;
  void save(const Item& item) override;
  void remove(int id) override;


};