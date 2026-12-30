#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <termios.h>
#include <unistd.h>
#include "styles.h"
#include "option.h"
#include "render.h"

char readInput() {
    termios originalSettings{};
    tcgetattr(STDIN_FILENO, &originalSettings);

    termios inputSettings = originalSettings;
    inputSettings.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
    tcsetattr(STDIN_FILENO, TCSANOW, &inputSettings);

    char input = static_cast<char>(std::getchar());
    if (input == '\033') {
        const char bracket = static_cast<char>(std::getchar());
        const char direction = static_cast<char>(std::getchar());
        if (bracket == '[' && direction == 'A') input = 'w';
        else if (bracket == '[' && direction == 'B') input = 's';
    } else if (input == '\r' || input == '\n') {
        input = 'r';
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &originalSettings);
    return input;
}

int main() {
    int choice = 0;
    while (true) {
        render(choice);
        const char input = readInput();

        if (input == 'q' || input == 'Q') {
            std::cout << "Exiting installer.\n";
            break;
        } else if (input == 'r' || input == 'R') {
            // Run installation
            clearScreen();
            std::cout << BOLD << GREEN << "\n📦 Starting Installation...\n" << RESET;
            std::cout << "------------------------------------------\n";

            for (const auto& opt : options) {
                if (opt.isSelected()) {
                    std::cout << "\n--> Running: " << opt.getName() << "\n";
                    int result = std::system(opt.getCommand().c_str());
                    if (result == 0) {
                        std::cout << GREEN << "    [SUCCESS]" << RESET << "\n";
                    } else {
                        std::cout << RED << "    [FAILED OR SKIPPED]" << RESET << "\n";
                    }
                }
            }

            std::cout << "\n" << BOLD << GREEN << "✨ All selected tasks completed!" << RESET << "\n";
            break;
        } else if (input == ' ') {
            // Toggle selection on current row
            options[choice].setSelected(!options[choice].isSelected());
        } else if (input == 'w' || input == 'W') {
            if (choice > 0) choice--;
        } else if (input == 's' || input == 'S') {
            if (choice < (int)options.size() - 1) choice++;
        }
    }

    return 0;
}
