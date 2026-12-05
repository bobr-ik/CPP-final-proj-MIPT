#include "ReportService.h"

#include <algorithm>
#include <stdexcept>

#include "ReportService.h"

int64_t ReportService::getTotalRevenue() const {
  int64_t revenue = 0;

  auto orders = order_repository_.getAll();

  std::for_each(orders.begin(), orders.end(), [&revenue](const Order& order) {
    if (order.getOrderStatus() == OrderStatus::PAID) {
      revenue += order.getTotalPrice();
    }
  });

  return revenue;
}

int ReportService::getTotalOrdersCount() const {
  return static_cast<int>(order_repository_.getAll().size());
}

int ReportService::getItemsSoldCount(int item_id) const {
  if (!item_repository_.getById(item_id)) {
    throw std::invalid_argument("Item does not exist");
  }

  int count = 0;
  std::for_each(order_repository_.getAll().begin(), order_repository_.getAll().end(),
                [&count, item_id](const Order& order) {
                  if (order.getOrderStatus() != OrderStatus::PAID) {
                    return;
                  }

                  std::for_each(order.getItems().begin(), order.getItems().end(),
                                [&count, item_id](const OrderItem& item) {
                                  if (item.item_id == item_id) {
                                    count += item.quantity;
                                  }
                                });
                });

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