#pragma once

#include <optional>
#include <string>

#include "../domain/repository/IUserRepository.h"

class AuthService {
 private:
  IUserRepository& user_repository_;

 public:
  explicit AuthService(IUserRepository& user_repository)
      : user_repository_(user_repository) {}

  std::optional<User> authenticate(
      const std::string& login,
      const std::string& password) const;

  User registerUser(
      const std::string& login,
      const std::string& password) const;
};