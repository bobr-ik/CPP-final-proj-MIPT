#pragma once
#include "Cart.h"

#include <stdexcept>
#include <vector>

int Cart::next_id_ = 1;

int Cart::generateId() { return next_id_++; }

void Cart::validateQuantity(const int quantity) {
  if (quantity <= 0) {
    throw std::invalid_argument("Quantity should be positive");
  }
}
void Cart::validateItemId(const int item_id) {
  if (item_id <= 0) {
    throw std::invalid_argument("Item id should be positive");
  }
}

Cart::Cart(int user_id) : id_(generateId()), user_id_(user_id) {}

void Cart::addItem(int item_id, int quantity) {
  validateItemId(item_id);
  validateQuantity(quantity);

  for (auto& item : items_) {
    if (item.item_id == item_id) {
      item.quantity += quantity;
      return;
    }
  }

  items_.push_back(CartItem{item_id, quantity});
}

void Cart::removeItem(int item_id) {
  validateItemId(item_id);

  for (auto it = items_.begin(); it != items_.end(); ++it) {
    if (it->item_id == item_id) {
      items_.erase(it);
      return;
    }
  }

  throw std::invalid_argument("Item not found in cart");
}

void Cart::setQuantity(int item_id, int quantity) {
  validateItemId(item_id);

  if (quantity < 0) {
    throw std::invalid_argument("Quantity cannot be negative");
  }
  if (quantity == 0) {
    removeItem(item_id);
    return;
  }
  for (auto& item : items_) {
    if (item.item_id == item_id) {
      item.quantity = quantity;
      return;
    }
  }
  throw std::invalid_argument("Item not found in cart");
}

void Cart::clear() {
  items_.clear();
}