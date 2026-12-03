#pragma once
#include <string>

class Item {
 private:
  int id;
  int category_id;
  std::string name;
  std::string description;

  static int nextId;
  static int generateId();

  static void validateName(const std::string& password);

 public:
  Item(std::string name, std::string description, int category_id);

  const int getId() const { return id; }
  const int getCategoryId() const { return category_id; }
  const std::string& getName() const { return name; }
  const std::string& getDescription() const { return description; }
};