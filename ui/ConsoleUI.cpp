
#include "ConsoleUI.h"

#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>

void printPrice(int64_t price) {
  std::cout << price / 100 << '.' << std::setw(2) << std::setfill('0') << price % 100
            << std::setfill(' ');
}

int readInt(const std::string& prompt) {
  int value;

  while (true) {
    std::cout << prompt;

    if (std::cin >> value) {
      return value;
    }

    std::cout << "Invalid input. Enter an integer.\n";

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
}

std::string readString(const std::string& prompt) {
  std::string value;
  std::cout << prompt;
  std::getline(std::cin >> std::ws, value);
  return value;
}

ConsoleUI::ConsoleUI(AuthService& auth_service, AdminService& admin_service,
                     CartService& cart_service, OrderService& order_service,
                     IItemRepository& item_repository)
    : auth_service_(auth_service),
      admin_service_(admin_service),
      cart_service_(cart_service),
      order_service_(order_service),
      item_repository_(item_repository) {}

void ConsoleUI::run() {
  running_ = true;

  while (running_) {
    if (!current_user_) {
      runGuestMenu();
    } else if (current_user_->isAdmin()) {
      runAdminMenu();
    } else {
      runCustomerMenu();
    }
  }
}

void ConsoleUI::runMenu(const std::string& title, const std::vector<Command>& commands) {
  while (running_) {
    std::cout << "\n========== " << title << " ==========\n";

    for (const auto& command : commands) {
      std::cout << command.id << ". " << command.name << '\n';
    }

    std::cout << "0. Exit\n";

    int choice = readInt("Choose command: ");

    if (choice == 0) {
      running_ = false;
      return;
    }

    auto it = std::find_if(commands.begin(), commands.end(),
                           [choice](const Command& command) { return command.id == choice; });

    if (it == commands.end()) {
      std::cout << "Unknown command\n";
      continue;
    }

    try {
      it->handler();
    } catch (const std::exception& e) {
      std::cout << "Error: " << e.what() << '\n';
    }
  }
}

// ==================== MENUS ====================

void ConsoleUI::runGuestMenu() {
  runMenu("GUEST", {
                       {1, "Login", [this] { login(); }},
                       {2, "Browse items", [this] { browseItems(); }},
                   });
}

void ConsoleUI::runCustomerMenu() {
  runMenu("CUSTOMER", {
                          {1, "Browse items", [this] { browseItems(); }},
                          {2, "View cart", [this] { viewCart(); }},
                          {3, "My orders", [this] { viewOrders(); }},
                          {4, "Logout", [this] { logout(); }},
                      });
}

void ConsoleUI::runAdminMenu() {
  runMenu("ADMIN", {
                       {1, "Browse items", [this] { browseItems(); }},
                       {2, "Add item", [this] { addItem(); }},
                       {3, "Remove item", [this] { removeItem(); }},
                       {4, "Update item", [this] { updateItem(); }},
                       {5, "Add category", [this] { addCategory(); }},
                       {6, "Remove category", [this] { removeCategory(); }},
                       {7, "Logout", [this] { logout(); }},
                   });
}

// ==================== AUTH ====================

void ConsoleUI::login() {
  std::string login = readString("Login: ");
  std::string password = readString("Password: ");

  current_user_ = auth_service_.authenticate(login, password);

  if (current_user_) {
    std::cout << "Welcome, " << current_user_->getLogin() << "!\n";
  } else {
    std::cout << "Invalid login or password\n";
  }
}

void ConsoleUI::logout() {
  current_user_.reset();
  std::cout << "Logged out\n";
}

// ==================== ITEMS ====================

void ConsoleUI::browseItems() {
  auto items = item_repository_.getAll();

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

// ==================== CART ====================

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

// ==================== ORDERS ====================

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
      order_service_.payOrder(order_id, current_user_->getId());
      std::cout << "Order paid\n";
      break;

    case 2:
      order_service_.cancelOrder(order_id, current_user_->getId());
      std::cout << "Order cancelled\n";
      break;

    default:
      std::cout << "Unknown command\n";
  }
}

// ==================== ADMIN ====================

void ConsoleUI::addItem() {
  int category_id = readInt("Category ID: ");
  std::string name = readString("Name: ");
  std::string description = readString("Description: ");
  int64_t price = readInt("Price in kopecks: ");

  int item_id = admin_service_.addItem(category_id, name, description, price);

  std::cout << "Item created. ID: " << item_id << '\n';
}

void ConsoleUI::removeItem() {
  int item_id = readInt("Item ID: ");

  admin_service_.removeItem(item_id);

  std::cout << "Item removed\n";
}

void ConsoleUI::updateItem() {
  int item_id = readInt("Item ID: ");
  int category_id = readInt("New category ID: ");
  std::string name = readString("New name: ");
  std::string description = readString("New description: ");
  int64_t price = readInt("New price in kopecks: ");

  admin_service_.updateItem(item_id, category_id, name, description, price);

  std::cout << "Item updated\n";
}

void ConsoleUI::addCategory() {
  std::string name = readString("Category name: ");

  int category_id = admin_service_.addCategory(name);

  std::cout << "Category created. ID: " << category_id << '\n';
}

void ConsoleUI::removeCategory() {
  int category_id = readInt("Category ID: ");

  admin_service_.removeCategory(category_id);

  std::cout << "Category removed\n";
}
