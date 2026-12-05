#include "InMemoryOrderRepository.h"

std::optional<Order> InMemoryOrderRepository::getById(int id) const {
  for (size_t i = 0; i < orders_.size(); ++i) {
    if (orders_[i].getId() == id) {
      return orders_[i];
    }
  }
  return std::nullopt;
}

std::vector<Order> InMemoryOrderRepository::getByUserId(int user_id) const {
  std::vector<Order> ans;
  for (size_t i = 0; i < orders_.size(); ++i) {
    if (orders_[i].getUserId() == user_id) {
      ans.push_back(orders_[i]);
    }
  }
  return ans;
}

std::vector<Order> InMemoryOrderRepository::getAll() const { return orders_; }

void InMemoryOrderRepository::save(const Order& order) {
  for (size_t i = 0; i < orders_.size(); ++i) {
    if (orders_[i].getId() == order.getId()) {
      orders_[i] = order;
      return;
    }
  }
  orders_.push_back(order);
}

void InMemoryOrderRepository::remove(int id) {
  for (size_t i = 0; i < orders_.size(); ++i) {
    if (orders_[i].getId() == id) {
      orders_.erase(orders_.begin() + i);
      return;
    }
  }
}
