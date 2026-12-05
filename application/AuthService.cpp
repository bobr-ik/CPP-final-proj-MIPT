#pragma once

#include "AuthService.h"

#include <optional>
#include <stdexcept>
#include <string>

#include "../domain/User.h"

std::optional<User> AuthService::authenticate(const std::string& login,
                                              const std::string& password) const {
  std::optional<User> user = user_repository_.getByLogin(login);

  if (!user || !user->checkPassword(password)) {
    return std::nullopt;
  }

  return user;
}

User AuthService::registerUser(const std::string& login, const std::string& password) const {
  if (user_repository_.getByLogin(login)) {
    throw std::invalid_argument("Login is already taken");
  }

  User user(login, password, Role::CUSTOMER);

  user_repository_.save(user);

  return user;
}