#pragma once
#include <optional>
#include <vector>

#include "domain/Item.h"

class IItemRepository {
 public:
  virtual ~IItemRepository() = default;
  virtual std::optional<Item> getById(int id) const = 0;
  virtual std::vector<Item> getByCategoryId(int categoryId) const = 0;
  virtual std::vector<Item> getAll() const = 0;
  virtual void save(const Item& item) = 0;
  virtual void remove(int id) = 0;
};