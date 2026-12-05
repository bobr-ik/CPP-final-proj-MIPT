#pragma once
#include <vector>

struct CartItem {
  int item_id;
  int quantity;
};

class Cart {
 private:
  int id_;
  int user_id_;
  std::vector<CartItem> items_;

  static int next_id_;
  static int generateId();
  static void validateQuantity(const int quantity);
  static void validateItemId(const int quantity);

 public:
  Cart(int user_id);

  int getId() const { return id_; }
  int getUserId() const { return user_id_; }
  const std::vector<CartItem>& getItems() const { return items_; }

  void addItem(int item_id, int quantity);
  void removeItem(int item_id);
  void setQuantity(int item_id, int quantity);
  void clear();

  bool isEmpty() const { return items_.empty(); }
};