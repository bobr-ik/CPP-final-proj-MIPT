#pragma once


#include "ItemDiscount.h"
#include <stdexcept>

// class ItemDiscount : public IDiscount {
//  protected:
//   int id_;
//   std::string promo_;

//   int item_id;
//   int usage_limit_;
//   int usage_count_ = 0;
//   int discount_percent_;

//   void validatePromo(std::string promo);
//   void validateUsageLimit(int usage_limit);
//   void validateDiscountPercent(int discount_percent);

//  public:
//   ItemDiscount(int id, std::string promo, int item_id, int usage_limit, int discount_percent);

//   virtual int64_t calculateDiscount(const Order& order) const override;

//   int getId() const { return id_; }
//   const std::string& getPromo() const { return promo_; }
//   int getUsageLimit() const { return usage_limit_; }

//   void registerUsage() override;
//   bool canBeApplied() const override;
// };

int ItemDiscount::next_id_ = 1;

int ItemDiscount::generateId() { return next_id_++; }

void ItemDiscount::validatePromo(std::string promo) {
  if (promo.size() < 3 || promo.size() > 32) {
    throw std::invalid_argument("Promo must contain 3-32 characters");
  }
}
void ItemDiscount::validateUsageLimit(int usage_limit) {
  if (usage_limit <= 0) {
    throw std::invalid_argument("Usage limit must be more than 0");
  }
}
void ItemDiscount::validateDiscountPercent(int discount_percent) {
  if (discount_percent <= 0) {
    throw std::invalid_argument("Usage limit must be more than 0");
  }
}