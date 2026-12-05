#pragma once

#include <cstdint>
#include <string>
#include "../domain/Order.h"

void printPrice(int64_t price);
int readInt(const std::string& message);
std::string readString(const std::string& message);
std::string statusToString(OrderStatus status);