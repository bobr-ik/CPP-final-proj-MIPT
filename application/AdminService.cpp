
#include "AdminService.h"

#include <memory>
#include <stdexcept>

#include "../domain/Item.h"
#include "../domain/Category.h"
#include "../domain/Discounts/ItemDiscount.h"
#include "../domain/Discounts/CategoryDiscount.h"
#include "../domain/Discounts/GlobalDiscount.h"


int AdminService::addItem(
    int category_id,
    const std::string& name,
    const std::string& description,
    int64_t price) {

  if (!category_repository_.getById(category_id)) {
    throw std::invalid_argument("Category does not exist");
  }

  Item item{name, description, category_id, price};

  item_repository_.save(item);

  return item.getId();
}

void AdminService::removeItem(int item_id) {
  if (!item_repository_.getById(item_id)) {
    throw std::invalid_argument("Item does not exist");
  }

  item_repository_.remove(item_id);
}

void AdminService::updateItem(
    int item_id,
    int category_id,
    const std::string& name,
    const std::string& description,
    int64_t price) {

  if (!item_repository_.getById(item_id)) {
    throw std::invalid_argument("Item does not exist");
  }

  if (!category_repository_.getById(category_id)) {
    throw std::invalid_argument("Category does not exist");
  }

  Item item = *item_repository_.getById(item_id);
  item.update(name, description, category_id, price);
  item_repository_.save(item);
}

int AdminService::addCategory(const std::string& name) {
  Category category(name);

  category_repository_.save(category);

  return category.getId();
}

void AdminService::removeCategory(int category_id) {
  if (!category_repository_.getById(category_id)) {
    throw std::invalid_argument("Category does not exist");
  }

  if (!item_repository_.getByCategoryId(category_id).empty()) {
    throw std::invalid_argument("Category contains items");
  }

  category_repository_.remove(category_id);
}

int AdminService::addItemDiscount(
    const std::string& promo,
    int item_id,
    int usage_limit,
    int discount_percent) {

  if (!item_repository_.getById(item_id)) {
    throw std::invalid_argument("Item does not exist");
  }

  auto discount = std::make_shared<ItemDiscount>(
      promo, item_id, usage_limit, discount_percent);

  discount_repository_.save(discount);

  return discount->getId();
}

int AdminService::addCategoryDiscount(
    const std::string& promo,
    int category_id,
    int usage_limit,
    int discount_percent) {

  if (!category_repository_.getById(category_id)) {
    throw std::invalid_argument("Category does not exist");
  }

  auto discount = std::make_shared<CategoryDiscount>(
      promo, category_id, usage_limit, discount_percent);

  discount_repository_.save(discount);

  return discount->getId();
}

int AdminService::addGlobalDiscount(
    const std::string& promo,
    int usage_limit,
    int discount_percent) {

  auto discount = std::make_shared<GlobalDiscount>(
      promo, usage_limit, discount_percent);

  discount_repository_.save(discount);

  return discount->getId();
}

void AdminService::removeDiscount(int discount_id) {
  if (!discount_repository_.getById(discount_id)) {
    throw std::invalid_argument("Discount does not exist");
  }

  discount_repository_.remove(discount_id);
}