#pragma once
#include <optional>
#include <vector>

#include "domain/Category.h"

class ICategoryRepository {
 public:
  virtual ~ICategoryRepository() = default;
  virtual std::optional<Category> getById(int id) const = 0;
  virtual std::vector<Category> getAll() const = 0;
  virtual void save(const Category& category) = 0;
  virtual void remove(int id) = 0;
};