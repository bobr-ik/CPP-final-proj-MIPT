#pragma once
#include <string>

enum class Role { ADMIN, CUSTOMER };

class User {
 private:
  int id_;
  std::string login_;
  std::string password_;
  Role role_;

  static int next_id_;
  static int generateId();

  static void validateLogin(const std::string& login);
  static void validatePassword(const std::string& password);
  static void validateRole(const Role role);

 public:
  User(std::string login, std::string pwd, Role role);

  int getId() const { return id_; }
  const std::string& getLogin() const { return login_; }
  Role getRole() const { return role_; }
  bool isAdmin() const { return role_ == Role::ADMIN; }
  bool checkPassword(const std::string& pwd) const { return password_ == pwd; }
};