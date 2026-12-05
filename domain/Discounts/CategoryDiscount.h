#pragma once

#include <cstdint>
#include <string>

#include "IDiscount.h"

class CategoryDiscount : public IDiscount {
 protected:
  int id_;
  std::string promo_;

  int category_id_;
  int usage_limit_;
  int usage_count_ = 0;
  int discount_percent_;

  void validatePromo(const std::string& promo);
  void validateUsageLimit(int usage_limit);
  void validateDiscountPercent(int discount_percent);

 public:
  CategoryDiscount(std::string promo, int category_id, int usage_limit, int discount_percent);

  virtual void useDiscount(std::vector<OrderItem>& order_items) const override;

  int getId() const override { return id_; }
  const std::string& getPromo() const override { return promo_; }
  int getUsageLimit() const override { return usage_limit_; }

  int getUsageCount() const override { return usage_count_; }
  int getDiscountPercent() const override { return discount_percent_; }
  std::string getType() const override { return "Category"; }

  int getCategoryId() const { return category_id_; }

  void registerUsage() override;
  bool canBeApplied() const override;
};