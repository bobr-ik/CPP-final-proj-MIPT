#pragma once
#include <optional>
#include <vector>


#include "../domain/repository/ICartRepository.h"

class InMemoryCartRepository : public ICartRepository {
 public:
  std::optional<Cart> getById(int id) const override;
  std::optional<Cart> getByUserId(int user_id) const override;
  void save(const Cart& cart) override;
  void remove(int id) override;
  
 private:
  std::vector<Cart> carts_;
};