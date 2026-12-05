#include "InMemoryDiscountRepository.h"

std::optional<std::shared_ptr<IDiscount>> InMemoryDiscountRepository::getById(int id) const {
  for (size_t i = 0; i < discounts_.size(); ++i) {
    if (discounts_[i]->getId() == id) {
      return discounts_[i];
    }
  }
  return std::nullopt;
}

std::vector<std::shared_ptr<IDiscount>> InMemoryDiscountRepository::getAll() const {
  return discounts_;
}

void InMemoryDiscountRepository::save(std::shared_ptr<IDiscount> discount) {
  for (size_t i = 0; i < discounts_.size(); ++i) {
    if (discounts_[i]->getId() == discount->getId()) {
      discounts_[i] = discount; // Обновляем существующую
      return;
    }
  }
  discounts_.push_back(discount); // Добавляем новую
}

void InMemoryDiscountRepository::remove(int id) {
  for (size_t i = 0; i < discounts_.size(); ++i) {
    if (discounts_[i]->getId() == id) {
      discounts_.erase(discounts_.begin() + i);
      return;
    }
  }
}