#include "ConsoleUI.h"

void ConsoleUI::runGuestMenu() {
  runMenu("GUEST", {
                       {1, "Login", [this] { login(); }},
                       {2, "Register", [this] { registerUser(); }},
                       {3, "Browse items", [this] { browseItems(); }},
                   });
}
void ConsoleUI::runCustomerMenu() {
  runMenu("CUSTOMER", {
      {1, "Browse items", [this] { browseItems(); }},
      {2, "View cart", [this] { viewCart(); }},
      {3, "Form order", [this] { formOrder(); }},
      {4, "My orders", [this] { viewOrders(); }},
      {5, "Logout", [this] { logout(); }},
  });
}

void ConsoleUI::runAdminMenu() {
  runMenu("ADMIN", {
                       {1, "Browse items", [this] { browseItems(); }},
                       {2, "Add item", [this] { addItem(); }},
                       {3, "Remove item", [this] { removeItem(); }},
                       {4, "Update item", [this] { updateItem(); }},
                       {5, "Browse categories", [this] { browseCategories(); }},
                       {6, "Add category", [this] { addCategory(); }},
                       {7, "Remove category", [this] { removeCategory(); }},
                       {8, "Manage discounts", [this] { runDiscountMenu(); }},
                       {9, "Reports", [this] { runReportMenu(); }},
                       {10, "Logout", [this] { logout(); }},
                   });
}

void ConsoleUI::runDiscountMenu() {
  runMenu("DISCOUNTS", {
                           {1, "Browse discounts", [this] { browseDiscounts(); }},
                           {2, "Add item discount", [this] { addItemDiscount(); }},
                           {3, "Add category discount", [this] { addCategoryDiscount(); }},
                           {4, "Add global discount", [this] { addGlobalDiscount(); }},
                           {5, "Remove discount", [this] { removeDiscount(); }},
                           {6, "Back", [this] { menu_changed_ = true; }},
                       });
}

void ConsoleUI::runReportMenu() {
  runMenu("REPORTS", {
                         {1, "Total revenue", [this] { showTotalRevenue(); }},
                         {2, "Total orders count", [this] { showTotalOrdersCount(); }},
                         {3, "Items sold count", [this] { showItemsSoldCount(); }},
                         {4, "Category sales count", [this] { showCategorySalesCount(); }},
                         {5, "Back", [this] { menu_changed_ = true; }},
                     });
}