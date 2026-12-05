#pragma once
#include <optional>
#include <vector>
#include <string>

#include "domain/User.h"

class IUserRepository {
 public:
  virtual ~IUserRepository() = default;
  virtual std::optional<User> getById(int id) const = 0;
  virtual std::optional<User> getByLogin(std::string& login) const = 0;
  virtual std::vector<User> getAll() const = 0;
  virtual void save(const User& user) const = 0;
  virtual void remove(int id) = 0;
};