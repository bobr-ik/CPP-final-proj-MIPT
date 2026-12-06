#pragma once

#include "IAIapi.h"

class AIService {
 private:
  IAIapi& ai_api_;

 public:
  explicit AIService(IAIapi& ai_api) : ai_api_(ai_api) {}

  std::string ask(const std::string& message) { return ai_api_.sendMessage(message); }

  std::string getDecriptionByName(const std::string& name) {
    return ai_api_.sendMessage(
        "Напиши короткое описание для товара (не больше 100 символов) в интернет-магазине. Учти "
        "название товара: " +
        name + " можно сразу начинать с описания, без упоминания товара");
  }
};