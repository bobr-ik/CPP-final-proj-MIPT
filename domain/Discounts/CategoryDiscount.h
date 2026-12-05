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
  double discount_percent_;

  void validatePromo(std::string promo);
  void validateUsageLimit(int usage_limit);
  void validateDiscountPercent(double discount_percent);

  static int next_id_;
  static int generateId();

 public:
  CategoryDiscount(std::string promo, int category_id, int usage_limit,
                   double discount_percent);

  virtual int64_t calculateDiscount(const Order& order) const override;

  int getId() const override { return id_; }
  const std::string& getPromo() const { return promo_; }
  int getUsageLimit() const { return usage_limit_; }

  void registerUsage() override;
  bool canBeApplied() const override;
};