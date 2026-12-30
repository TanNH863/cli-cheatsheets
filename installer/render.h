#pragma once

#ifndef RENDER_H
#define RENDER_H

#include <iostream>
#include "styles.h"
#include "option.h"

inline void clearScreen() {
    std::cout << "\033[2J\033[1;1H";
}

inline void render(int choice) {
    clearScreen();
    std::cout << BOLD << CYAN << "==========================================" << RESET << "\n";
    std::cout << BOLD << CYAN << "   🚀 C++ Interactive CLI Setup Wizard    " << RESET << "\n";
    std::cout << BOLD << CYAN << "==========================================" << RESET << "\n\n";

    std::cout << "Use " << YELLOW << "[W/S]" << RESET << " or " << YELLOW << "[Up/Down]" << RESET
              << " to navigate, " << YELLOW << "[Space]" << RESET << " to toggle, "
              << YELLOW << "[Enter]" << RESET << " to run.\n\n";

    for (size_t i = 0; i < options.size(); ++i) {
        if (static_cast<int>(i) == choice) {
            std::cout << CYAN << " > " << RESET;
        } else {
            std::cout << "   ";
        }

        if (options[i].isSelected()) {
            std::cout << "[" << GREEN << "x" << RESET << "] ";
        } else {
            std::cout << "[ ] ";
        }
        std::cout << BOLD << options[i].getName() << RESET << " - "
                  << options[i].getDescription() << "\n";
    }

    std::cout << "\n(Press 'r' to Run Selected, 'q' to Quit)\n";
    std::cout << "\nPress a key: ";
}

#endif // RENDER_H
