#pragma once
#include "Category.h"

#include <stdexcept>

int Category::next_id_ = 1;

int Category::generateId() { return next_id_++; }

void Category::validateName(const std::string& name) {
  if (name.empty()) {
    throw std::invalid_argument("Name cannot be empty");
  }

  if (name.size() < 3 || name.size() > 64) {
    throw std::invalid_argument("Name must contain 3-64 characters");
  }
}

Category::Category(std::string name) : name_(std::move(name)), id_(generateId()) {
  validateName(name_);
}