#pragma once

#include "AuthService.h"

#include <optional>
#include <string>

std::optional<User> AuthService::authenticate(const std::string& login,
                                              const std::string& password) const {
  std::optional<User> user = user_repository_.getByLogin(login);

  if (!user || !user->checkPassword(password)) {
    return std::nullopt;
  }

  return user;
}