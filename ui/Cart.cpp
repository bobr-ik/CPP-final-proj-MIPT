#pragma once

#include "ConsoleUI.h"
#include "UItools.cpp"

void ConsoleUI::viewCart() {
  if (!current_user_) {
    return;
  }

  Cart cart = cart_service_.getCart(current_user_->getId());

  if (cart.isEmpty()) {
    std::cout << "Your cart is empty\n";
    return;
  }

  std::cout << "\n========== CART ==========\n";

  for (const auto& cart_item : cart.getItems()) {
    std::cout << "Item ID: " << cart_item.item_id << ", quantity: " << cart_item.quantity;

    auto item = item_repository_.getById(cart_item.item_id);

    if (item) {
      std::cout << ", name: " << item->getName() << ", price: ";
      printPrice(item->getPrice());
    } else {
      std::cout << ", item no longer exists";
    }

    std::cout << '\n';
  }

  std::cout << "\n1. Change quantity\n"
            << "2. Remove item\n"
            << "3. Create order\n"
            << "0. Return\n";

  int choice = readInt("Choose command: ");

  switch (choice) {
    case 1: {
      int item_id = readInt("Item ID: ");
      int quantity = readInt("New quantity: ");

      cart_service_.setQuantity(current_user_->getId(), item_id, quantity);

      std::cout << "Quantity updated\n";
      break;
    }

    case 2: {
      int item_id = readInt("Item ID: ");

      cart_service_.removeItem(current_user_->getId(), item_id);

      std::cout << "Item removed\n";
      break;
    }

    case 3: {
      int order_id = order_service_.createOrder(current_user_->getId());

      std::cout << "Order created. ID: " << order_id << '\n';
      break;
    }

    case 0:
      return;

    default:
      std::cout << "Unknown command\n";
  }
}