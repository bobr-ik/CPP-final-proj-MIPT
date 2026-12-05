#include "InMemoryOrderRepository.h"

std::optional<Order> InMemoryOrderRepository::getById(int id) const {
  return InMemoryBaseRepository<Order>::getById(id);
}

std::vector<Order> InMemoryOrderRepository::getAll() const {
  return InMemoryBaseRepository<Order>::getAll();
}

void InMemoryOrderRepository::save(const Order& order) {
  InMemoryBaseRepository<Order>::save(order);
}

void InMemoryOrderRepository::remove(int id) { InMemoryBaseRepository<Order>::remove(id); }

std::vector<Order> InMemoryOrderRepository::getByUserId(int user_id) const {
  std::vector<Order> ans;
  for (size_t i = 0; i < storage_.size(); ++i) {
    if (storage_[i].getUserId() == user_id) {
      ans.push_back(storage_[i]);
    }
  }
  return ans;
}