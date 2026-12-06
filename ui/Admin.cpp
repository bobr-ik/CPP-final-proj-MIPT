#include <iostream>
#include "ConsoleUI.h"
#include "UItools.h"


void ConsoleUI::addItem() {
  int category_id = readInt("Category ID: ");
  std::string name = readString("Name: ");
  std::string description = readString("Description (write AUTO to generate by AI): ");

  if (description == "AUTO") {
    description = ai_service_.getDecriptionByName(name);
  }
  std::cout << "Generated description: " << description << '\n';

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

void ConsoleUI::addItemDiscount() {
  std::string promo;
  int item_id;
  int usage_limit;
  int discount_percent;

  std::cout << "Promo code: ";
  std::cin >> promo;

  std::cout << "Item ID: ";
  std::cin >> item_id;

  std::cout << "Usage limit: ";
  std::cin >> usage_limit;

  std::cout << "Discount percent: ";
  std::cin >> discount_percent;

  int id = admin_service_.addItemDiscount(promo, item_id, usage_limit, discount_percent);

  std::cout << "Discount created. ID: " << id << '\n';
}

void ConsoleUI::addCategoryDiscount() {
  std::string promo;
  int category_id;
  int usage_limit;
  int discount_percent;

  std::cout << "Promo code: ";
  std::cin >> promo;

  std::cout << "Category ID: ";
  std::cin >> category_id;

  std::cout << "Usage limit: ";
  std::cin >> usage_limit;

  std::cout << "Discount percent: ";
  std::cin >> discount_percent;

  int id = admin_service_.addCategoryDiscount(promo, category_id, usage_limit, discount_percent);

  std::cout << "Discount created. ID: " << id << '\n';
}

void ConsoleUI::addGlobalDiscount() {
  std::string promo;
  int usage_limit;
  int discount_percent;

  std::cout << "Promo code: ";
  std::cin >> promo;

  std::cout << "Usage limit: ";
  std::cin >> usage_limit;

  std::cout << "Discount percent: ";
  std::cin >> discount_percent;

  int id = admin_service_.addGlobalDiscount(promo, usage_limit, discount_percent);

  std::cout << "Discount created. ID: " << id << '\n';
}

void ConsoleUI::removeDiscount() {
  int discount_id;

  std::cout << "Discount ID: ";
  std::cin >> discount_id;

  admin_service_.removeDiscount(discount_id);

  std::cout << "Discount removed.\n";
}

void ConsoleUI::browseDiscounts() {
  auto discounts = admin_service_.getAllDiscounts();

  if (discounts.empty()) {
    std::cout << "No discounts available.\n";
    return;
  }

  for (const auto& discount : discounts) {
    std::cout << "-------------------------\n";
    std::cout << "ID: " << discount->getId() << '\n';
    std::cout << "Type: " << discount->getType() << '\n';
    std::cout << "Promo: " << discount->getPromo() << '\n';
    std::cout << "Discount: " << discount->getDiscountPercent() << "%\n";
    std::cout << "Usage: " << discount->getUsageCount() << "/" << discount->getUsageLimit() << '\n';
  }

  std::cout << "-------------------------\n";
}

void ConsoleUI::showTotalRevenue() {
  int64_t revenue = report_service_.getTotalRevenue();

  std::cout << "Total revenue: "
            << revenue / 100 << "."
            << (revenue % 100 < 10 ? "0" : "")
            << revenue % 100 << " RUB\n";
}

void ConsoleUI::showTotalOrdersCount() {
  int count = report_service_.getTotalOrdersCount();

  std::cout << "Total orders: " << count << '\n';
}

void ConsoleUI::showItemsSoldCount() {
  int item_id;

  std::cout << "Item ID: ";
  std::cin >> item_id;

  int count = report_service_.getItemsSoldCount(item_id);

  std::cout << "Items sold: " << count << '\n';
}

void ConsoleUI::showCategorySalesCount() {
  int category_id;

  std::cout << "Category ID: ";
  std::cin >> category_id;

  int count = report_service_.getCategorySalesCount(category_id);

  std::cout << "Category sales: " << count << '\n';
}