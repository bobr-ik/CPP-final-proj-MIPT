#pragma once
#include "Order.h"

#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

int Order::next_id_ = 1;

int Order::generateId() { return next_id_++; }

void Order::validateItems(const std::vector<OrderItem>& items) {
  if (items.empty()) {
    throw std::invalid_argument("Order cannot be empty");
  }

  for (const auto& item : items) {
    if (item.item_id <= 0) {
      throw std::invalid_argument("Item ID should be positive");
    }

    if (item.item_name.empty()) {
      throw std::invalid_argument("Item name cannot be empty");
    }

    if (item.quantity <= 0) {
      throw std::invalid_argument("Quantity should be positive");
    }

    if (item.price_at_purchase <= 0) {
      throw std::invalid_argument("Price should be positive");
    }

    if (item.category_id <= 0) {
      throw std::invalid_argument("Category ID should be positive");
    }
  }
}

Order::Order(int user_id, std::vector<OrderItem> items)
    : id_(generateId()),
      user_id_(user_id),
      items_(std::move(items)),
      status_(OrderStatus::CREATED) {
  validateItems(items_);
}

int64_t Order::getTotalPrice() const {
  int64_t total{};

  for (const auto& item : items_) {
    total += item.getTotalPrice();
  }
  return total;
}

void Order::pay() {
  if (status_ != OrderStatus::CREATED) {
    throw std::logic_error("Cannot pay this order");
  }

  status_ = OrderStatus::PAID;
}

void Order::cancel() {
  if (status_ != OrderStatus::CREATED) {
    throw std::logic_error("Cannot cancel this order");
  }

  status_ = OrderStatus::CANCELLED;
}