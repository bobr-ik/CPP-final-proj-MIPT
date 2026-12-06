#include "ItemService.h"

#include <algorithm>

std::vector<Item> ItemService::getAllItems() const {
  return item_repository_.getAll();
}

std::optional<Item> ItemService::getItemById(int item_id) const {
  return item_repository_.getById(item_id);
}

std::vector<Item> ItemService::getItemsByCategory(int category_id) const {
  auto items = item_repository_.getAll();
  std::vector<Item> result;

  std::copy_if(
      items.begin(),
      items.end(),
      std::back_inserter(result),
      [category_id](const Item& item) {
        return item.getCategory() == category_id;
      });

  return result;
}