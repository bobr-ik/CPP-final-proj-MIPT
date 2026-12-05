#pragma once

#include "ConsoleUI.h"
#include "UItools.cpp"

void ConsoleUI::viewOrders() {
  if (!current_user_) {
    return;
  }

  auto orders = order_service_.getUserOrders(current_user_->getId());

  if (orders.empty()) {
    std::cout << "You have no orders\n";
    return;
  }

  std::cout << "\n========== MY ORDERS ==========\n";

  for (const auto& order : orders) {
    std::cout << "\nOrder ID: " << order.getId() << "\nTotal: ";

    printPrice(order.getTotalPrice());

    std::cout << "\nItems:\n";

    for (const auto& item : order.getItems()) {
      std::cout << "  " << item.item_name << " x" << item.quantity << " = ";

      printPrice(item.getTotalPrice());

      std::cout << '\n';
    }

    std::cout << "--------------------------\n";
  }

  std::cout << "\n1. Pay order\n"
            << "2. Cancel order\n"
            << "0. Return\n";

  int choice = readInt("Choose command: ");

  if (choice == 0) {
    return;
  }

  int order_id = readInt("Order ID: ");

  switch (choice) {
    case 1:
      order_service_.payOrder(current_user_->getId(), order_id);
      std::cout << "Order paid\n";
      break;

    case 2:
      order_service_.payOrder(current_user_->getId(), order_id);
      std::cout << "Order cancelled\n";
      break;

    default:
      std::cout << "Unknown command\n";
  }
}