#pragma once
#include <optional>
#include <vector>

#include "../domain/repository/IOrderRepository.h"

class InMemoryOrderRepository : public IOrderRepository {
 public:
  std::optional<Order> getById(int id) const override;
  std::vector<Order> getByUserId(int user_id) const override;
  std::vector<Order> getAll() const override;
  void save(const Order& order) override;
  void remove(int id) override;

 private:
  std::vector<Order> orders_;
};