#include "InMemoryCartRepository.h"

std::optional<Cart> InMemoryCartRepository::getById(int id) const {
  return InMemoryBaseRepository<Cart>::getById(id);
}

void InMemoryCartRepository::save(const Cart& cart) {
  InMemoryBaseRepository<Cart>::save(cart);
}

std::optional<Cart> InMemoryCartRepository::getByUserId(int user_id) const {
  for (size_t i = 0; i < storage_.size(); ++i) {
    if (storage_[i].getUserId() == user_id) {
      return storage_[i];
    }
  }
  return std::nullopt;
}

void InMemoryCartRepository::add(int user_id, int item_id, int quantity) {
  auto cartOptional = getByUserId(user_id);
  if (cartOptional.has_value()) {
    Cart cart = cartOptional.value();
    cart.addItem(item_id, quantity);
    save(cart);
  } else {
    Cart newCart(user_id);
    newCart.addItem(item_id, quantity);
    save(newCart);
  }
}