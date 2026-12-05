#pragma once
#include <vector>
#include <optional>

template <typename T>
class InMemoryBaseRepository {
 public:
  virtual ~InMemoryBaseRepository() = default;

  std::optional<T> getById(int id) const;
  std::vector<T> getAll() const;
  void save(const T& object);
  void remove(int id);

 protected:
  std::vector<T> storage_;
};