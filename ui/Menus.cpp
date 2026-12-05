#pragma once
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
                       {7, "Manage discounts", [this] { runDiscountMenu(); }},
                       {8, "Reports", [this] { runReportMenu(); }},
                       {9, "Logout", [this] { logout(); }},
                   });
}

void ConsoleUI::runDiscountMenu() {
  runMenu("DISCOUNTS", {
                           {1, "Browse discounts", [this] { browseDiscounts(); }},
                           {2, "Add item discount", [this] { addItemDiscount(); }},
                           {3, "Add category discount", [this] { addCategoryDiscount(); }},
                           {4, "Add global discount", [this] { addGlobalDiscount(); }},
                           {5, "Remove discount", [this] { removeDiscount(); }},
                           {6, "Back", [this] {}},
                       });
}

void ConsoleUI::runReportMenu() {
  runMenu("REPORTS", {
                         {1, "Total revenue", [this] { showTotalRevenue(); }},
                         {2, "Total orders count", [this] { showTotalOrdersCount(); }},
                         {3, "Items sold count", [this] { showItemsSoldCount(); }},
                         {4, "Category sales count", [this] { showCategorySalesCount(); }},
                         {5, "Back", [this] {}},
                     });
}