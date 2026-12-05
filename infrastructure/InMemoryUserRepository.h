#pragma once
#include <optional>
#include <vector>
#include <string>

#include "../domain/repository/IUserRepository.h"

class InMemoryUserRepository : public IUserRepository {
 public:
  std::optional<User> getById(int id) const override;
  std::optional<User> getByLogin(const std::string& login) const override;
  std::vector<User> getAll() const override;
  void save(const User& user) override;
  void remove(int id) override;

 private:
  std::vector<User> users_;
};