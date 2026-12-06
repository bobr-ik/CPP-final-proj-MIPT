#include <cstdlib>
#include <iostream>
#include <string>

#include "GigaChatClient.h"

int main() {
  try {
    const char* key =
        "MmI5M2YzNTgtNWRlNC00NWU1LTgwNDktZjNhMGI2MGVlYTIwOjczMmVmZTBhLTY5OTMtNDZjNC1iY2U0LWRlYzY3MD"
        "hjYTE1MA==";

    GigaChatClient client(key);

    while (true) {
      std::string name;
      std::cin >> name;

      std::string answer = client.sendMessage(
          "Напиши короткое описание для товара (не больше 100 символов) в интернет-магазине. Учти название товара: " + name + " можно сразу начинать с описания, без упоминания товара");

      std::cout << answer << '\n';
    }

  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  return 0;
}