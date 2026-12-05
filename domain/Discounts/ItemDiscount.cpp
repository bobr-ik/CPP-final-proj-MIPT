#pragma once

#include "ItemDiscount.h"

#include <cstdint>
#include <stdexcept>

int ItemDiscount::next_id_ = 1;

int ItemDiscount::generateId() { return next_id_++; }

void ItemDiscount::validatePromo(const std::string& promo) {
  if (promo.size() < 3 || promo.size() > 32) {
    throw std::invalid_argument("Promo must contain 3-32 characters");
  }
}
void ItemDiscount::validateUsageLimit(int usage_limit) {
  if (usage_limit <= 0) {
    throw std::invalid_argument("Usage limit must be more than 0");
  }
}
void ItemDiscount::validateDiscountPercent(double discount_percent) {
  if (discount_percent <= 0 || 100 < discount_percent) {
    throw std::invalid_argument("discount percent must be from 1 to 100");
  }
}

ItemDiscount::ItemDiscount(std::string promo, int item_id, int usage_limit, double discount_percent)
    : id_(generateId()),
      promo_(promo),
      item_id_(item_id),
      usage_count_(0),
      usage_limit_(usage_limit),
      discount_percent_(discount_percent) {
  validateDiscountPercent(discount_percent);
  validateUsageLimit(usage_limit);
  validatePromo(promo);
}

int64_t ItemDiscount::calculateDiscount(const Order& order) const {
  double total_discount{};

  for (const auto& item : order.getItems()) {
    if (item.item_id == item_id_) {
      total_discount += (discount_percent_ / 100) * item.price_at_purchase * item.quantity;
    }
  }
  return static_cast<int64_t>(total_discount);
}

void ItemDiscount::registerUsage() {
  if (!canBeApplied()) {
    throw std::logic_error("No usages available");
  }

  ++usage_count_;
}

bool ItemDiscount::canBeApplied() const { return usage_count_ < usage_limit_; }