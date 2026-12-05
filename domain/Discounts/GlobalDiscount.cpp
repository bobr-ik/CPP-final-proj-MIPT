#pragma once

#include "GlobalDiscount.h"

#include <stdexcept>

int GlobalDiscount::next_id_ = 1;

int GlobalDiscount::generateId() { return next_id_++; }

void GlobalDiscount::validatePromo(const std::string& promo) {
  if (promo.size() < 3 || promo.size() > 32) {
    throw std::invalid_argument("Promo must contain 3-32 characters");
  }
}
void GlobalDiscount::validateUsageLimit(int usage_limit) {
  if (usage_limit <= 0) {
    throw std::invalid_argument("Usage limit must be more than 0");
  }
}
void GlobalDiscount::validateDiscountPercent(int discount_percent) {
  if (discount_percent <= 0 || 100 < discount_percent) {
    throw std::invalid_argument("discount percent must be from 1 to 100");
  }
}

GlobalDiscount::GlobalDiscount(std::string promo, int usage_limit, int discount_percent)
    : id_(generateId()),
      promo_(promo),
      usage_count_(0),
      usage_limit_(usage_limit),
      discount_percent_(discount_percent) {
  validateDiscountPercent(discount_percent);
  validateUsageLimit(usage_limit);
  validatePromo(promo);
}

void GlobalDiscount::useDiscount(std::vector<OrderItem>& order_items) const {
  for (auto& item : order_items) {
    item.price_after_discounts = item.price_after_discounts * (100 - discount_percent_) / 100;
  }
}

void GlobalDiscount::registerUsage() {
  if (!canBeApplied()) {
    throw std::logic_error("No usages available");
  }

  ++usage_count_;
}

bool GlobalDiscount::canBeApplied() const { return usage_count_ < usage_limit_; }