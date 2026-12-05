#include "UItools.h"

#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>


void printPrice(int64_t price) {
  std::cout << price / 100 << '.' << std::setw(2) << std::setfill('0') << price % 100
            << std::setfill(' ');
}

int readInt(const std::string& prompt) {
  int value;

  while (true) {
    std::cout << prompt;

    if (std::cin >> value) {
      return value;
    }

    std::cout << "Invalid input. Enter an integer.\n";

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }
}

std::string readString(const std::string& prompt) {
  std::string value;
  std::cout << prompt;
  std::getline(std::cin >> std::ws, value);
  return value;
}

std::string statusToString(OrderStatus status) {
  switch (status) {
    case OrderStatus::CREATED:
      return "Created";
    case OrderStatus::PAID:
      return "Paid";
    case OrderStatus::CANCELLED:
      return "Cancelled";
  }

  return "Unknown";
}