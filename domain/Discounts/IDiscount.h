#pragma once

#include <cstdint>

class Order;

class IDiscount {
 public:
  virtual int64_t calculateDiscount(Order& order) const = 0;
  virtual void registerUsage() = 0;
  virtual bool canBeApplied() const = 0;

  virtual ~IDiscount() = default;
};