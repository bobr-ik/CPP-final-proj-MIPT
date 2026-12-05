#pragma once
#include <optional>
#include <vector>

#include "domain/Order.h"

class IOrderRepository {
 public:
  virtual ~IOrderRepository() = default;
  virtual std::optional<Order> getById(int id) const = 0;
  virtual std::vector<Order> getByUserId(int userId) const = 0;
  virtual std::vector<Order> getAll() const = 0;
  virtual void save(const Order& Order) = 0;
  virtual void remove(int id) = 0;
};