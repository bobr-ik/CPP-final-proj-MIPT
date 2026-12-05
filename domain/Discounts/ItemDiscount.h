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

  void validatePromo(const std::string& promo);
  void validateUsageLimit(int usage_limit);
  void validateDiscountPercent(int discount_percent);

 public:
  ItemDiscount(std::string promo, int item_id, int usage_limit, int discount_percent);

  virtual void useDiscount(std::vector<OrderItem>& order_items) const override;

  int getId() const override { return id_; }
  const std::string& getPromo() const override { return promo_; }
  int getUsageLimit() const override { return usage_limit_; }
  int getUsageCount() const override { return usage_count_; }
  int getDiscountPercent() const override { return discount_percent_; }
  std::string getType() const override { return "Item"; }

  void registerUsage() override;
  bool canBeApplied() const override;
};