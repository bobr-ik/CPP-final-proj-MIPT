#pragma once
#include <string>

enum class Role { ADMIN, CUSTOMER };

class User {
 private:
  int id;
  std::string login;
  std::string password;
  Role role;

  static int nextId;
  static int generateId();

  static void validateLogin(const std::string& login);
  static void validatePassword(const std::string& password);

 public:
  User(std::string login, std::string pwd, Role role);

  const int getId() const { return id; }
  const std::string& getLogin() const { return login; }
  Role getRole() const { return role; }
  bool isAdmin() const { return role == Role::ADMIN; }
  bool checkPassword(const std::string& pwd) const { return password == pwd; }
};