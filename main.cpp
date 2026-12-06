
#include <exception>
#include <iostream>

#include "AI/AIService.h"
#include "application/AdminService.h"
#include "application/AuthService.h"
#include "application/CartService.h"
#include "application/OrderService.h"
#include "infrastructure/InMemoryCartRepository.h"
#include "infrastructure/InMemoryCategoryRepository.h"
#include "infrastructure/InMemoryDiscountRepository.h"
#include "infrastructure/InMemoryItemRepository.h"
#include "infrastructure/InMemoryOrderRepository.h"
#include "infrastructure/InMemoryUserRepository.h"
#include "ui/ConsoleUI.h"
#include "AI/GigaChatClient.h"
#include "mock/MockData.h"


int main() {
  try {
    InMemoryUserRepository user_repository;
    InMemoryItemRepository item_repository;
    InMemoryCategoryRepository category_repository;
    InMemoryCartRepository cart_repository;
    InMemoryOrderRepository order_repository;
    InMemoryDiscountRepository discount_repository;
    GigaChatClient gigachat("MmI5M2YzNTgtNWRlNC00NWU1LTgwNDktZjNhMGI2MGVlYTIwOjczMmVmZTBhLTY5OTMtNDZjNC1iY2U0LWRlYzY3MDhjYTE1MA==");  //  P.s. Знаю, что это харам, нужно все в переменные окружения выносить, никогда не публиковать открытые ключи, но это учебны проект, так что не злитесь
    

    AuthService auth_service(user_repository);

    AdminService admin_service(item_repository, category_repository, discount_repository);

    CartService cart_service(cart_repository, item_repository);

    OrderService order_service(cart_repository, item_repository, order_repository,
                               discount_repository);

    ReportService report_service(order_repository, item_repository, category_repository);

    AIService ai_service(gigachat);

    User admin("admin", "admin1234", Role::ADMIN);
    user_repository.save(admin);

    mockData(admin_service);

    

    ConsoleUI ui(auth_service, admin_service, cart_service, order_service, report_service, ai_service, item_repository);

    ui.run();

  } catch (const std::exception& e) {
    std::cerr << "Fatal error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}
