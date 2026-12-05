#pragma once

#include <optional>
#include <stdexcept>
#include <vector>

#include "CartService.h"

// class CartService {
//  private:
//   ICartRepository& cart_repository_;
//   IItemRepository& item_repository_;

//  public:
//   CartService(ICartRepository& cart_repository, IItemRepository& item_repository);

//   void addItem(int user_id, int item_id, int quantity);
//   void removeItem(int user_id, int item_id);
//   void setQuantity(int user_id, int item_id, int quantity);

//   Cart getCart(int user_id) const;
//   void clearCart(int user_id);
// };

void CartService::addItem(int user_id, int item_id, int quantity) {
  std::optional<Item> item = item_repository_.getById(item_id);
  if (!item) {
    throw std::invalid_argument("No such item");
  }
  cart_repository_.add(user_id, item_id, quantity);
}

void CartService::removeItem(int user_id, int item_id) {
  std::optional<Item> item = item_repository_.getById(item_id);
  if (!item) {
    throw std::invalid_argument("No such item");
  }
  if (!cart_repository_.isContained(user_id, item_id)) {
    return;
  }
  cart_repository_.removeByID(user_id, item_id);
}