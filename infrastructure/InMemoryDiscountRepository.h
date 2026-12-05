#pragma once
#include <memory>
#include <optional>
#include <vector>

#include "../domain/repository/IDiscountRepository.h"
#include "../domain/Discounts/IDiscount.h"

class InMemoryDiscountRepository : public IDiscountRepository {
 public:
  std::optional<std::shared_ptr<IDiscount>> getById(int id) const override;
  std::vector<std::shared_ptr<IDiscount>> getAll() const override;
  void save(std::shared_ptr<IDiscount> discount) override;
  void remove(int id) override;
  
 private:
  std::vector<std::shared_ptr<IDiscount>> discounts_;
};