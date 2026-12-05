#pragma once

#include <vector>

#include "../domain/repository/ICartRepository.h"
#include "../domain/repository/IDiscountRepository.h"
#include "../domain/repository/IItemRepository.h"
#include "../domain/repository/IOrderRepository.h"

class OrderService {
 private:
  ICartRepository& cart_repository_;
  IItemRepository& item_repository_;
  IOrderRepository& order_repository_;
  IDiscountRepository& discount_repository_;

 public:
  OrderService(ICartRepository& cart_repository, IItemRepository& item_repository,
               IOrderRepository& order_repository, IDiscountRepository& discount_repository)
      : cart_repository_(cart_repository),
        item_repository_(item_repository),
        order_repository_(order_repository),
        discount_repository_(discount_repository) {}

  int createOrder(int user_id, const std::vector<std::string>& promo_codes = {});

  Order getOrder(int order_id) const;
  std::vector<Order> getUserOrders(int user_id) const;

  void payOrder(int user_id, int order_id);
  void cancelOrder(int user_id, int order_id);
};