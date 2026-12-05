#pragma once

#include <cstdint>
#include <string>

#include "IDiscount.h"

class ItemDiscount : public IDiscount {
 protected:
  int id_;
  std::string promo_;

  int item_id_;
  int usage_limit_;
  int usage_count_ = 0;
  int discount_percent_;

  static int next_id_;
  static int generateId();

  void validatePromo(const std::string& promo);
  void validateUsageLimit(int usage_limit);
  void validateDiscountPercent(int discount_percent);

 public:
  ItemDiscount(std::string promo, int item_id, int usage_limit, int discount_percent);

  virtual void useDiscount(std::vector<OrderItem>& order_items) const override;

  int getId() const override { return id_; }
  const std::string& getPromo() const { return promo_; }
  int getUsageLimit() const { return usage_limit_; }

  void registerUsage() override;
  bool canBeApplied() const override;
};