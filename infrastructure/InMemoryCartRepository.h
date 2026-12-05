#pragma once

#include "../domain/repository/ICartRepository.h"
#include "InMemoryBaseRepository.h"

class InMemoryCartRepository : public ICartRepository, public InMemoryBaseRepository<Cart> {
 public:
  std::optional<Cart> getById(int id) const override;
  void add(int user_id, int item_id, int quantity) override;
  void save(const Cart& cart) override;
  std::optional<Cart> getByUserId(int user_id) const override;
};