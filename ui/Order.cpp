#include <iostream>

#include "ConsoleUI.h"
#include "UItools.h"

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
    std::cout << "Order ID: " << order.getId() << '\n'
              << "Status: " << statusToString(order.getOrderStatus()) << '\n'
              << "Total: ";

    printPrice(order.getTotalPrice());
    std::cout << '\n';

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
      order_service_.cancelOrder(current_user_->getId(), order_id);
      std::cout << "Order cancelled\n";
      break;

    default:
      std::cout << "Unknown command\n";
  }
}

void ConsoleUI::formOrder() {
  std::vector<std::string> promo_codes;

  std::cout << "\nEnter promo codes one by one.\n"
            << "Type DONE when finished.\n";

  while (true) {
    std::string promo = readString("Promo code: ");

    if (promo == "DONE") {
      break;
    }

    if (promo.empty()) {
      continue;
    }

    promo_codes.push_back(promo);
  }

  try {
    int order_id =
        order_service_.createOrder(current_user_->getId(), promo_codes);

    std::cout << "Order #" << order_id << " created successfully!\n";
  } catch (const std::exception& e) {
    std::cout << "Error: " << e.what() << '\n';
  }
}