#pragma once

#include <cstdint>
#include "../Order.h"

class IDiscount {
 private:
  inline static int next_id_ = 1;

 protected:
  static int generateId() {
    return next_id_++;
  }

 public:
  virtual ~IDiscount() = default;

  virtual void useDiscount(
      std::vector<OrderItem>& order_items) const = 0;

  virtual void registerUsage() = 0;
  virtual bool canBeApplied() const = 0;
  virtual int getId() const = 0;
};