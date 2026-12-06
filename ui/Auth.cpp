#include <iostream>

#include "ConsoleUI.h"
#include "UItools.h"

void ConsoleUI::login() {
  std::string login = readString("Login: ");
  std::string password = readString("Password: ");

  auto user = auth_service_.authenticate(login, password);

  if (!user) {
    std::cout << "Invalid login or password\n";
    return;
  }

  current_user_ = *user;
  menu_changed_ = true;

  std::cout << "Welcome, " << current_user_->getLogin() << "!\n";
}

void ConsoleUI::logout() {
  current_user_.reset();
  std::cout << "Logged out\n";

  menu_changed_ = true;
}

void ConsoleUI::registerUser() {
  std::string login;
  std::string password;

  std::cout << "Login: ";
  std::cin >> login;

  std::cout << "Password: ";
  std::cin >> password;

  User user = auth_service_.registerUser(login, password);

  current_user_ = user;
  menu_changed_ = true;

  std::cout << "Registration successful!\n";
}

// ==================== ITEMS ====================

void ConsoleUI::browseItems() {
  auto items = item_service_.getAllItems();

  if (items.empty()) {
    std::cout << "No items available\n";
    return;
  }

  std::cout << "\n========== ITEMS ==========\n";

  for (const auto& item : items) {
    std::cout << "ID: " << item.getId() << '\n'
              << "Name: " << item.getName() << '\n'
              << "Description: " << item.getDescription() << '\n'
              << "Category ID: " << item.getCategory() << '\n'
              << "Price: ";

    printPrice(item.getPrice());

    std::cout << "\n--------------------------\n";
  }

  if (current_user_ && !current_user_->isAdmin()) {
    int item_id = readInt("Enter item ID to add to cart (0 to return): ");

    if (item_id == 0) {
      return;
    }

    int quantity = readInt("Quantity: ");

    cart_service_.addItem(current_user_->getId(), item_id, quantity);

    std::cout << "Item added to cart\n";
  }
}