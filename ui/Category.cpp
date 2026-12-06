#include <iostream>

#include "ConsoleUI.h"

void ConsoleUI::browseCategories() {
  std::cout << "\n========== CATEGORIES ==========\n";

  auto categories = category_service_.getAllCategories();

  if (categories.empty()) {
    std::cout << "No categories found.\n";
    return;
  }

  for (const auto& category : categories) {
    std::cout << "ID: " << category.getId()
              << " | Name: " << category.getName() << '\n';
  }
}