#pragma once

#include <cstdint>
#include <vector>

#include "../domain/repository/ICategoryRepository.h"
#include "../domain/repository/IItemRepository.h"
#include "../domain/repository/IOrderRepository.h"

class ReportService {
 private:
  IOrderRepository& order_repository_;
  IItemRepository& item_repository_;
  ICategoryRepository& category_repository_;

 public:
  ReportService(IOrderRepository& order_repository, IItemRepository& item_repository,
                ICategoryRepository& category_repository)
      : order_repository_(order_repository),
        item_repository_(item_repository),
        category_repository_(category_repository) {}

  int64_t getTotalRevenue() const;

  int getTotalOrdersCount() const;

  int getItemsSoldCount(int item_id) const;

  int getCategorySalesCount(int category_id) const;
};