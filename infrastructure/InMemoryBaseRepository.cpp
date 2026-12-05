#include "InMemoryBaseRepository.h"
#include "../domain/Category.h"
#include "../domain/Item.h"
#include "../domain/Cart.h"
#include "../domain/Order.h"
#include "../domain/User.h"

template <typename T>
std::optional<T> InMemoryBaseRepository<T>::getById(int id) const {
  for (size_t i = 0; i < storage_.size(); ++i) {
    if (storage_[i].getId() == id) {
      return storage_[i];
    }
  }
  return std::nullopt;
}

template <typename T>
std::vector<T> InMemoryBaseRepository<T>::getAll() const { return storage_; }

template <typename T>
void InMemoryBaseRepository<T>::save(const T& object) {
  for (size_t i = 0; i < storage_.size(); ++i) {
    if (storage_[i].getId() == object.getId()) {
      storage_[i] = object;
      return;
    }
  }
  storage_.push_back(object);
}

template <typename T>
void InMemoryBaseRepository<T>::remove(int id) {
  for (size_t i = 0; i < storage_.size(); ++i) {
    if (storage_[i].getId() == id) {
      storage_.erase(storage_.begin() + i);
      return;
    }
  }
}


template class InMemoryBaseRepository<Category>;
template class InMemoryBaseRepository<Item>;
template class InMemoryBaseRepository<Cart>;
template class InMemoryBaseRepository<Order>;
template class InMemoryBaseRepository<User>;