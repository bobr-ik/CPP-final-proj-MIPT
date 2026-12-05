#include "InMemoryUserRepository.h"

std::optional<User> InMemoryUserRepository::getById(int id) const {
  return InMemoryBaseRepository<User>::getById(id);
}

std::vector<User> InMemoryUserRepository::getAll() const {
  return InMemoryBaseRepository<User>::getAll();
}

void InMemoryUserRepository::save(const User& user) {
  InMemoryBaseRepository<User>::save(user);
}

void InMemoryUserRepository::remove(int id) { InMemoryBaseRepository<User>::remove(id); }


std::optional<User> InMemoryUserRepository::getByLogin(const std::string& login) const {
  for (size_t i = 0; i < storage_.size(); ++i) {
    if (storage_[i].getLogin() == login) return storage_[i];
  }
  return std::nullopt;
}