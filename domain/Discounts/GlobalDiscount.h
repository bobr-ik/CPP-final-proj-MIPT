#pragma once

#include <cstdint>
#include <string>

#include "IDiscount.h"

class GlobalDiscount : public IDiscount {
 protected:
  int id_;
  std::string promo_;

  int usage_limit_;
  int usage_count_ = 0;
  int discount_percent_;

  void validatePromo(const std::string& promo);
  void validateUsageLimit(int usage_limit);
  void validateDiscountPercent(int discount_percent);

 public:
  GlobalDiscount(std::string promo, int usage_limit, int discount_percent);

  virtual void useDiscount(std::vector<OrderItem>& order_items) const override;

  int getId() const override { return id_; }
  const std::string& getPromo() const override { return promo_; }
  int getUsageLimit() const override { return usage_limit_; }
  int getUsageCount() const override { return usage_count_; }
  int getDiscountPercent() const override { return discount_percent_; }
  std::string getType() const override { return "Global"; }

  void registerUsage() override;
  bool canBeApplied() const override;
};