#include "MockData.h"

void mockData(AdminService& admin_service) {
  // ==================== CATEGORIES ====================

  int electronics_id = admin_service.addCategory("Electronics");
  int books_id = admin_service.addCategory("Books");
  int accessories_id = admin_service.addCategory("Accessories");

  // ==================== ITEMS ====================

  int keyboard_id = admin_service.addItem(
      electronics_id, "Mechanical Keyboard",
      "RGB mechanical gaming keyboard", 899000);

  int mouse_id = admin_service.addItem(
      electronics_id, "Gaming Mouse",
      "Wireless gaming mouse", 449000);

  int headphones_id = admin_service.addItem(
      electronics_id, "Headphones",
      "Wireless noise cancelling headphones", 699000);

  admin_service.addItem(
      books_id, "C++ Programming Book",
      "Modern C++ programming guide", 180000);

  admin_service.addItem(
      accessories_id, "USB-C Hub",
      "Multiport USB-C adapter", 250000);

  admin_service.addItem(
      electronics_id, "Monitor",
      "27-inch 144Hz gaming monitor", 1999000);

  // ==================== DISCOUNTS ====================

  // Global discounts
  admin_service.addGlobalDiscount("WELCOME10", 100, 10);
  admin_service.addGlobalDiscount("SUMMER5", 100, 5);

  // Category discounts
  admin_service.addCategoryDiscount(
      "BOOKS20", books_id, 100, 20);

  // Item discounts
  admin_service.addItemDiscount(
      "MOUSE15", mouse_id, 100, 15);

  admin_service.addItemDiscount(
      "KEYBOARD25", keyboard_id, 50, 25);
}