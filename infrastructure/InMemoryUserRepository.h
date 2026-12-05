#pragma once

#include "../domain/repository/IUserRepository.h"
#include "InMemoryBaseRepository.h"

class InMemoryUserRepository : public IUserRepository, public InMemoryBaseRepository<User> {
 public:
  std::optional<User> getById(int id) const override;
  std::optional<User> getByLogin(const std::string& login) const override;
  std::vector<User> getAll() const override;
  void save(const User& user) override;
  void remove(int id) override;
};