#pragma once
#include <cstdint>
#include <string>
#include <vector>

enum class OrderStatus { CREATED, PAID, CANCELLED };

struct OrderItem {
  int item_id;
  std::string item_name;
  int category_id;
  int quantity;
  int64_t price_at_purchase;  // копейки
  int64_t price_after_discounts; 

  int64_t getTotalPrice() const { return quantity * price_after_discounts; }
};

class Order {
 private:
  int id_;
  int user_id_;
  std::vector<OrderItem> items_;
  OrderStatus status_;
  std::vector<int> discounts_;

  static int next_id_;
  static int generateId();
  static void validateItems(const std::vector<OrderItem>& items);

 public:
  Order(int user_id, std::vector<OrderItem> items);

  int getId() const { return id_; }
  int getUserId() const { return user_id_; }
  const std::vector<OrderItem>& getItems() const { return items_; }
  OrderStatus getOrderStatus() const { return status_; }

  int64_t getTotalPrice() const;

  void pay();
  void cancel();
};