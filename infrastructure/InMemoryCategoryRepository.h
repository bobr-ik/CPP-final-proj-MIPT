#pragma once
#include <optional>
#include <vector>


#include "../domain/repository/ICategoryRepository.h"

class InMemoryCategoryRepository : public ICategoryRepository {
 public:
  std::optional<Category> getById(int id) const override;
  std::vector<Category> getAll() const override;
  void save(const Category& category) override;
  void remove(int id) override;
  
 private:
  std::vector<Category> categories_;
};