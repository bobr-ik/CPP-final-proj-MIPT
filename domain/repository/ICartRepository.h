#pragma once
#include <optional>

#include "../Cart.h"

class ICartRepository {
 public:
  virtual ~ICartRepository() = default;
  virtual std::optional<Cart> getById(int id) const = 0;
  virtual std::optional<Cart> getByUserId(int user_id) const = 0;
  virtual void add(int user_id, int item_id, int quantity) = 0;
  virtual void removeByID(int user_id, int item_id) = 0;
  virtual void setQuantity(int user_id, int item_id) = 0;
  virtual void clear(int user_id) = 0;
  virtual bool isEmpty(int user_id) = 0;
  virtual bool isContained(int user_id, int item_id) = 0; 
};