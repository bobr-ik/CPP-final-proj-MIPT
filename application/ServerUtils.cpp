#pragma once

#include <stdexcept>
#include <string>

template <typename Repository>
auto getRequired(
    const Repository& repository,
    int id,
    const std::string& entity_name) {

  auto entity = repository.getById(id);

  if (!entity) {
    throw std::invalid_argument(
        entity_name + " does not exist");
  }

  return *entity;
}

template <typename Container, typename Function>
void forEach(const Container& container, Function function) {
  for (const auto& element : container) {
    function(element);
  }
}