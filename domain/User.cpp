#include "User.h"

#include <stdexcept>

int User::next_id_ = 1;

int User::generateId() { return next_id_++; }

void User::validateLogin(const std::string& login) {
  if (login.empty()) {
    throw std::invalid_argument("Login cannot be empty");
  }

  if (login.size() < 3 || login.size() > 32) {
    throw std::invalid_argument("Login must contain 3-32 characters");
  }
}

void User::validatePassword(const std::string& password) {
  if (password.size() < 8) {
    throw std::invalid_argument("Password must contain at least 8 characters");
  }
}

void User::validateRole(Role role) {
  if (role != Role::ADMIN && role != Role::CUSTOMER) {
    throw std::invalid_argument("Invalid user role");
  }
}

User::User(std::string login, std::string pwd, Role role)
    : id_(generateId()), login_(std::move(login)), password_(std::move(pwd)), role_(role) {
  validateLogin(login_);
  validatePassword(password_);
  validateRole(role_);
}