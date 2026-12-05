#pragma once
#include <string>

class Category {
 private:
  int id_;
  std::string name_;
  
  static int next_id_;
  static int generateId();
  static void validateName(const std::string& name);

 public:
  Category(std::string name);

  const int getId() const { return id_; }
  const std::string& getName() const { return name_; }
};