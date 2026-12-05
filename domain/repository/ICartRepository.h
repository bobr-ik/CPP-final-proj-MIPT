#pragma once
#include <optional>

#include "../Cart.h"

class ICartRepository {
 public:
  virtual ~ICartRepository() = default;
  virtual std::optional<Cart> getById(int id) const = 0;
  virtual std::optional<Cart> getByUserId(int user_id) const = 0;
  virtual void save(const Cart& cart) = 0;
  virtual void remove(int id) = 0;
};