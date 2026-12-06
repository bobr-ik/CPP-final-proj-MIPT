#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "../AI/AIService.h"
#include "../application/AdminService.h"
#include "../application/AuthService.h"
#include "../application/CartService.h"
#include "../application/CategoryService.h"
#include "../application/ItemService.h"
#include "../application/OrderService.h"
#include "../application/ReportService.h"

class ConsoleUI {
 private:
  AuthService& auth_service_;
  AdminService& admin_service_;
  CartService& cart_service_;
  OrderService& order_service_;
  ReportService& report_service_;
  AIService& ai_service_;
  ItemService& item_service_;
  CategoryService& category_service_;

  bool running_ = true;
  bool menu_changed_ = false;

  std::optional<User> current_user_;

  struct Command {
    int id;
    std::string name;
    std::function<void()> handler;
  };

  void runMenu(const std::string& title, const std::vector<Command>& commands);

  void runGuestMenu();
  void runCustomerMenu();
  void runAdminMenu();

  // Авторизация
  void login();
  void registerUser();
  void logout();

  // Покупатель
  void browseItems();
  void viewCart();
  void viewOrders();
  void formOrder();

  // Администратор
  void addItem();
  void removeItem();
  void updateItem();
  void addCategory();
  void removeCategory();
  void browseCategories();

  void runDiscountMenu();

  void addItemDiscount();
  void addCategoryDiscount();
  void addGlobalDiscount();
  void removeDiscount();
  void browseDiscounts();

  void runReportMenu();

  void showTotalRevenue();
  void showTotalOrdersCount();
  void showItemsSoldCount();
  void showCategorySalesCount();

 public:
  ConsoleUI(AuthService& auth_service, AdminService& admin_service, CartService& cart_service,
            OrderService& order_service, ReportService& report_service, AIService& ai_service,
            ItemService& item_service, CategoryService& category_service)
      : auth_service_(auth_service),
        admin_service_(admin_service),
        cart_service_(cart_service),
        order_service_(order_service),
        report_service_(report_service),
        ai_service_(ai_service),
        item_service_(item_service),
        category_service_(category_service) {}

  void run();
};