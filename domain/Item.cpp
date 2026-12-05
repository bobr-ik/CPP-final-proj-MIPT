#pragma once

#include "Item.h"
#include <stdexcept>

// class Item {
//  private:
//   int id_;
//   int category_id_;
//   int64_t price_; // Копейки
//   std::string name_;
//   std::string description_;

//   static int next_id_;
//   static int generateId();

//   static void validateName(const std::string& password);
//   static void validatePrice(const int64_t price);

//  public:
//   Item(std::string name, std::string description, int category_id, int64_t price);

//   int getId() const { return id_; }
//   int getCategory() const { return category_id_; }
//   int64_t getPrice() const { return price_; }
//   const std::string& getName() const { return name_; }
//   const std::string& getDescription() const { return description_; }
// };

int Item::next_id_ = 1;

int Item::generateId() { return next_id_++; }

void Item::validateName(const std::string& name) {
  if (name.empty()) {
    throw std::invalid_argument("Name cannot be empty");
  }

  if (name.size() < 3 || name.size() > 32) {
    throw std::invalid_argument("Login must contain 3-32 characters");
  }
}