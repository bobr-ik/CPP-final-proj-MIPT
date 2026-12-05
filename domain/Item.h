#pragma once
#include <string>

class Item {
 private:
  int id;
  int category_id;
  double price;
  std::string name;
  std::string description;

  static int nextId;
  static int generateId();

  static void validateName(const std::string& password);
  static void validatePrice(const double price);
  static void validateCategory(int category_id);

 public:
  Item(std::string name, std::string description, int category_id, double price);

  const int getId() const { return id; }
  int getCategory() const { return category_id; }
  const double getPrice() const { return price; }
  const std::string& getName() const { return name; }
  const std::string& getDescription() const { return description; }
};
