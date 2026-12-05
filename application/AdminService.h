#pragma once

#include <string>

#include "../domain/repository/ICategoryRepository.h"
#include "../domain/repository/IDiscountRepository.h"
#include "../domain/repository/IItemRepository.h"

class AdminService {
 private:
  IItemRepository& item_repository_;
  ICategoryRepository& category_repository_;
  IDiscountRepository& discount_repository_;

 public:
  AdminService(IItemRepository& item_repository, ICategoryRepository& category_repository,
               IDiscountRepository& discount_repository)
      : item_repository_(item_repository),
        category_repository_(category_repository),
        discount_repository_(discount_repository) {}

  int addItem(int category_id, const std::string& name, const std::string& description,
              int64_t price);

  void removeItem(int item_id);
  void updateItem(int item_id, int category_id, const std::string& name,
                  const std::string& description, int64_t price);

  int addCategory(const std::string& name);
  void removeCategory(int category_id);

  std::vector<std::shared_ptr<IDiscount>> getAllDiscounts() const;

  int addItemDiscount(const std::string& promo, int item_id, int usage_limit, int discount_percent);

  int addCategoryDiscount(const std::string& promo, int category_id, int usage_limit,
                          int discount_percent);

  int addGlobalDiscount(const std::string& promo, int usage_limit, int discount_percent);

  void removeDiscount(int discount_id);

};