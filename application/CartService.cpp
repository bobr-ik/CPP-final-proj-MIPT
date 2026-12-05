#pragma once

#include "CartService.h"

#include <optional>
#include <stdexcept>

Cart CartService::getCart(int user_id) {
  std::optional<Cart> cart = cart_repository_.getByUserId(user_id);

  if (!cart) {
    Cart new_cart(user_id);
    cart_repository_.save(new_cart);
    return new_cart;
  }

  return *cart;
}

void CartService::addItem(int user_id, int item_id, int quantity) {
  if (!item_repository_.getById(item_id)) {
    throw std::invalid_argument("No such item");
  }

  Cart cart = getCart(user_id);
  cart.addItem(item_id, quantity);
  cart_repository_.save(cart);
}

void CartService::removeItem(int user_id, int item_id) {
  Cart cart = getCart(user_id);
  cart.removeItem(item_id);
  cart_repository_.save(cart);
}

void CartService::setQuantity(int user_id, int item_id, int quantity) {
  Cart cart = getCart(user_id);
  cart.setQuantity(item_id, quantity);
  cart_repository_.save(cart);
}

void CartService::clearCart(int user_id) {
  Cart cart = getCart(user_id);
  cart.clear();
  cart_repository_.save(cart);
}