#pragma once

#include <optional>
#include <vector>

#include "../domain/Item.h"
#include "../domain/repository/IItemRepository.h"

class ItemService {
 private:
  IItemRepository& item_repository_;

 public:
  explicit ItemService(IItemRepository& item_repository)
      : item_repository_(item_repository) {}

  std::vector<Item> getAllItems() const;
  std::optional<Item> getItemById(int item_id) const;
  std::vector<Item> getItemsByCategory(int category_id) const;
};