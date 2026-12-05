#pragma once

#include <cstdint>
#include "../Order.h"

class IDiscount {
 public:
  virtual int64_t calculateDiscount(const Order& order) const = 0;
  virtual void registerUsage() = 0;
  virtual bool canBeApplied() const = 0;
  virtual int getId() const = 0;

  virtual ~IDiscount() = default;
};