#pragma once

#include <cstdint>
#include "../Order.h"

class IDiscount {
 public:
  virtual void useDiscount(std::vector<OrderItem>& order_items) const = 0;
  virtual void registerUsage() = 0;
  virtual bool canBeApplied() const = 0;
  virtual int getId() const = 0;

  virtual ~IDiscount() = default;
};