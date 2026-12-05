#pragma once

#include <vector>

#include "../domain/Cart.h"
#include "../domain/repository/ICartRepository.h"
#include "../domain/repository/IItemRepository.h"

class CartService {
 private:
  ICartRepository& cart_repository_;
  IItemRepository& item_repository_;

 public:
  CartService(ICartRepository& cart_repository, IItemRepository& item_repository)
      : cart_repository_(cart_repository), item_repository_(item_repository) {}

  void addItem(int user_id, int item_id, int quantity);
  void removeItem(int user_id, int item_id);
  void setQuantity(int user_id, int item_id, int quantity);

  Cart getCart(int user_id) const;
  void clearCart(int user_id);
};