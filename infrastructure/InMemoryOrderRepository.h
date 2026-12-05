#pragma once

#include "../domain/repository/IOrderRepository.h"
#include "InMemoryBaseRepository.h"

class InMemoryOrderRepository : public IOrderRepository, public InMemoryBaseRepository<Order>  {
 public:
  std::optional<Order> getById(int id) const override;
  std::vector<Order> getByUserId(int user_id) const override;
  std::vector<Order> getAll() const override;
  void save(const Order& order) override;
  void remove(int id) override;
};