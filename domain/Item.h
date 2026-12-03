#pragma once
#include <memory>
#include <string>

#include "./Category.h"

class Item {
 private:
  int id;
  std::shared_ptr<Category> category;
  double price;
  std::string name;
  std::string description;

  static int nextId;
  static int generateId();

  static void validateName(const std::string& password);
  static void validatePrice(const double price);
  static void validateCategory(std::shared_ptr<Category> category);

 public:
  Item(std::string name, std::string description, std::shared_ptr<Category> category, double price);

  const int getId() const { return id; }
  std::shared_ptr<Category> getCategory() const { return category; }
  const double getPrice() const { return price; }
  const std::string& getName() const { return name; }
  const std::string& getDescription() const { return description; }
};
