#pragma once

#include <functional>
#include <optional>
#include <string>
#include <vector>

#include "../application/AdminService.h"
#include "../application/AuthService.h"
#include "../application/CartService.h"
#include "../application/OrderService.h"
#include "../application/ReportService.h"
#include "../AI/AIService.h"

class ConsoleUI {
 private:
  AuthService& auth_service_;
  AdminService& admin_service_;
  CartService& cart_service_;
  OrderService& order_service_;
  ReportService& report_service_;
  AIService& ai_service_;
  IItemRepository& item_repository_;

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
            IItemRepository& item_repository)
      : auth_service_(auth_service),
        admin_service_(admin_service),
        cart_service_(cart_service),
        order_service_(order_service),
        report_service_(report_service),
        ai_service_(ai_service),
        item_repository_(item_repository) {}

  void run();
};