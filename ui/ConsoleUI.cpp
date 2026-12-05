#include "ConsoleUI.h"

#include <algorithm>
#include <iostream>

#include "UItools.h"

void ConsoleUI::run() {
  running_ = true;

  while (running_) {
    if (!current_user_) {
      runGuestMenu();
    } else if (current_user_->isAdmin()) {
      runAdminMenu();
    } else {
      runCustomerMenu();
    }
  }
}

void ConsoleUI::runMenu(const std::string& title, const std::vector<Command>& commands) {
  while (running_) {
    std::cout << "\n========== " << title << " ==========\n";

    for (const auto& command : commands) {
      std::cout << command.id << ". " << command.name << '\n';
    }

    std::cout << "0. Exit\n";

    int choice = readInt("Choose command: ");

    if (choice == 0) {
      running_ = false;
      return;
    }

    auto it = std::find_if(commands.begin(), commands.end(),
                           [choice](const Command& command) { return command.id == choice; });

    if (it == commands.end()) {
      std::cout << "Unknown command\n";
      continue;
    }

    try {
      it->handler();

      if (menu_changed_) {
        menu_changed_ = false;
        return;
      }
    } catch (const std::exception& e) {
      std::cout << "Error: " << e.what() << '\n';
    }
  }
}
