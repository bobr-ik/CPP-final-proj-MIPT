#pragma once
#include <string>

class Item {
 private:
  int id_;
  int category_id_;
  double price_;
  std::string name_;
  std::string description_;

  static int next_id_;
  static int generateId();

  static void validateName(const std::string& password);
  static void validatePrice(const double price);
  static void validateCategory(int category_id);

 public:
  Item(std::string name, std::string description, int category_id, double price);

  const int getId() const { return id_; }
  int getCategory() const { return category_id_; }
  const double getPrice() const { return price_; }
  const std::string& getName() const { return name_; }
  const std::string& getDescription() const { return description_; }
};
