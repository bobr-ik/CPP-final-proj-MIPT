#pragma once
#include <memory>
#include <optional>
#include <vector>

#include "domain/Discounts/IDiscount.h"

class IDiscountRepository {
 public:
  virtual ~IDiscountRepository() = default;
  virtual std::optional<std::shared_ptr<IDiscount>> getById(int id) const = 0;
  virtual std::vector<std::shared_ptr<IDiscount>> getAll() const = 0;
  virtual void save(std::shared_ptr<IDiscount> discount) = 0;
  virtual void remove(int id) = 0;
};