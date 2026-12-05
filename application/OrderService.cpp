#include "OrderService.h"

#include <memory>
#include <stdexcept>
#include <utility>

int OrderService::createOrder(int user_id) {
  std::optional<Cart> cart = cart_repository_.getByUserId(user_id);

  if (!cart || cart->isEmpty()) {
    throw std::invalid_argument("Cart is empty");
  }

  std::vector<OrderItem> order_items;

  for (const CartItem& cart_item : cart->getItems()) {
    std::optional<Item> item = item_repository_.getById(cart_item.item_id);

    if (!item) {
      throw std::invalid_argument("Item does not exist");
    }

    order_items.push_back(OrderItem{item->getId(), item->getName(), item->getCategory(),
                                    cart_item.quantity, item->getPrice(), item->getPrice()});
  }

  std::vector<std::shared_ptr<IDiscount>> applied_discounts;

  for (const auto& discount : discount_repository_.getAll()) {
    if (!discount->canBeApplied()) {
      continue;
    }

    discount->useDiscount(order_items);

    applied_discounts.push_back(discount);
  }

  Order order(user_id, std::move(order_items));

  order_repository_.save(order);

  for (const auto& discount : applied_discounts) {
    discount->registerUsage();
    discount_repository_.save(discount);
  }

  cart->clear();
  cart_repository_.save(*cart);

  return order.getId();
}

Order OrderService::getOrder(int order_id) const {
  std::optional<Order> order = order_repository_.getById(order_id);

  if (!order) {
    throw std::invalid_argument("Order does not exist");
  }

  return *order;
}

std::vector<Order> OrderService::getUserOrders(int user_id) const {
  return order_repository_.getByUserId(user_id);
}

void OrderService::payOrder(int user_id, int order_id) {
  Order order = getOrder(order_id);

  if (order.getUserId() != user_id) {
    throw std::invalid_argument("Access denied");
  }

  order.pay();
  order_repository_.save(order);
}

void OrderService::cancelOrder(int user_id, int order_id) {
  Order order = getOrder(order_id);

  if (order.getUserId() != user_id) {
    throw std::invalid_argument("Access denied");
  }

  order.cancel();
  order_repository_.save(order);
}
