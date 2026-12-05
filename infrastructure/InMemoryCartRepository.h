#pragma once
#include <optional>
#include <vector>

#include "../domain/repository/ICartRepository.h"

class InMemoryCartRepository : public ICartRepository {
 public:
  std::optional<Cart> getById(int id) const override;
  std::optional<Cart> getByUserId(int user_id) const override;
  void add(int user_id, int item_id, int quantity) override;
  virtual void removeByID(int user_id, int item_id) override;
  virtual void setQuantity(int user_id, int item_id) override;
  virtual void clear(int user_id) override;
  virtual bool isEmpty(int user_id) override;
  virtual bool isContained(int user_id, int item_id) override; 

 private:
  std::vector<Cart> carts_;
};