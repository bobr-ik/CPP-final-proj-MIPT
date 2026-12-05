#pragma once
#include <optional>
#include <vector>

#include "../domain/repository/ICartRepository.h"

class InMemoryCartRepository : public ICartRepository {
 public:
  std::optional<Cart> getById(int id) const override;
  std::optional<Cart> getByUserId(int user_id) const override;
  void add(int user_id, int item_id, int quantity) override;
  void removeByUserId(int user_id) override;
  void save(Cart& cart) override;

 private:
  std::vector<Cart> carts_;
};