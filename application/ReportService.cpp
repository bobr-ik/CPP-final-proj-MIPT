#include "ReportService.h"

#include <stdexcept>

int64_t ReportService::getTotalRevenue() const {
  int64_t revenue = 0;

  for (const Order& order : order_repository_.getAll()) {
    if (order.getOrderStatus() == OrderStatus::PAID) {
      revenue += order.getTotalPrice();
    }
  }

  return revenue;
}

int ReportService::getTotalOrdersCount() const {
  int count = 0;

  for (const Order& order : order_repository_.getAll()) {
    ++count;
  }

  return count;
}

int ReportService::getItemsSoldCount(int item_id) const {
  if (!item_repository_.getById(item_id)) {
    throw std::invalid_argument("Item does not exist");
  }

  int count = 0;

  for (const Order& order : order_repository_.getAll()) {
    if (order.getOrderStatus() != OrderStatus::PAID) {
      continue;
    }

    for (const OrderItem& item : order.getItems()) {
      if (item.item_id == item_id) {
        count += item.quantity;
      }
    }
  }

  return count;
}

int ReportService::getCategorySalesCount(int category_id) const {
  if (!category_repository_.getById(category_id)) {
    throw std::invalid_argument("Category does not exist");
  }

  int count = 0;

  for (const Order& order : order_repository_.getAll()) {
    if (order.getOrderStatus() != OrderStatus::PAID) {
      continue;
    }

    for (const OrderItem& item : order.getItems()) {
      if (item.category_id == category_id) {
        count += item.quantity;
      }
    }
  }

  return count;
}