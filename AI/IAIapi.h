#pragma once

#include <string>

class IAIapi {
 public:
  virtual ~IAIapi() = default;

  virtual std::string sendMessage(const std::string& message) = 0;
};