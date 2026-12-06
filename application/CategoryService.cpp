#include "CategoryService.h"

std::vector<Category> CategoryService::getAllCategories() const {
  return category_repository_.getAll();
}

std::optional<Category> CategoryService::getCategoryById(
    int category_id) const {
  return category_repository_.getById(category_id);
}