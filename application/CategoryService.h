#pragma once

#include <optional>
#include <vector>

#include "../domain/Category.h"
#include "../domain/repository/ICategoryRepository.h"

class CategoryService {
 private:
  ICategoryRepository& category_repository_;

 public:
  explicit CategoryService(ICategoryRepository& category_repository)
      : category_repository_(category_repository) {}

  std::vector<Category> getAllCategories() const;
  std::optional<Category> getCategoryById(int category_id) const;
};