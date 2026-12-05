// #include "InMemoryItemRepository.h"

// std::optional<Item> InMemoryItemRepository::getById(int id) const {
//   for (size_t i = 0; i < items_.size(); ++i) {
//     if (items_[i].getId() == id) {
//       return items_[i];
//     }
//   }
//   return std::nullopt;
// }

// std::vector<Item> InMemoryItemRepository::getByCategoryId(int category_id) const {
//   std::vector<Item> ans;
//   for (size_t i = 0; i < items_.size(); ++i) {
//     if (items_[i].getCategory() == category_id) {
//       ans.push_back(items_[i]);
//     }
//   }
//   return ans;
// }

// std::vector<Item> InMemoryItemRepository::getAll() const { return items_; }


// std::vector<Item> getAll() const override;
// void save(const Item& item) override;
// void remove(int id) override;

// private:
// std::vector<Item> items_;
// }
// ;

// std::optional<Category> InMemoryCategoryRepository::getById(int id) const {
//   for (size_t i = 0; i < categories_.size(); ++i) {
//     if (categories_[i].getId() == id) {
//       return categories_[i];
//     }
//   }
//   return std::nullopt;
// }

// std::vector<Category> InMemoryCategoryRepository::getAll() const { return categories_; }

// void InMemoryCategoryRepository::save(const Category& category) {
//   for (size_t i = 0; i < categories_.size(); ++i) {
//     if (categories_[i].getId() == category.getId()) {
//       categories_[i] = category;
//       return;
//     }
//   }
//   categories_.push_back(category);
// }

// void InMemoryCategoryRepository::remove(int id) {
//   for (size_t i = 0; i < categories_.size(); ++i) {
//     if (categories_[i].getId() == id) {
//       categories_.erase(categories_.begin() + i);
//       return;
//     }
//   }
// }