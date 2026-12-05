#pragma once

#include "Item.h"

#include <cstdint>
#include <stdexcept>

int Item::next_id_ = 1;

int Item::generateId() { return next_id_++; }

void Item::validateName(const std::string& name) {
  if (name.empty()) {
    throw std::invalid_argument("Name cannot be empty");
  }

  if (name.size() < 3 || name.size() > 32) {
    throw std::invalid_argument("Name must contain 3-32 characters");
  }
}

void Item::validatePrice(int64_t price) {
  if (price <= 0) {
    throw std::invalid_argument("Price should be positive");
  }
}

Item::Item(std::string name, std::string description, int category_id, int64_t price)
    : id_(generateId()),
      category_id_(category_id),
      price_(price),
      name_(std::move(name)),
      description_(std::move(description)) {
  validateName(name_);
  validatePrice(price_);
}

void Item::update(
    const std::string& name,
    const std::string& description,
    int category_id,
    int64_t price) {

  validateName(name);
  validatePrice(price);

  if (category_id <= 0) {
    throw std::invalid_argument("Invalid category ID");
  }

  name_ = name;
  description_ = description;
  category_id_ = category_id;
  price_ = price;
}