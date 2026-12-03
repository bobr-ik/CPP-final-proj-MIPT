#pragma once
#include <string>

class Category {
 private:
  int id;
  std::string name;

  static int generateId();
  static void validateId(const int id);
  static void validateName(const std::string& name);

 public:
  Category(std::string name);

  const int getId() const { return id; }
  const std::string& getName() const { return name; }
};