#include "InputHandler.h"
#include <iostream>
#include <limits>
#include <string>

int InputHandler::getIntInput(const std::string& prompt, int min, int max) {
    int input;
    while (true) {
        std::cout << prompt;
        std::cin >> input;

        if (std::cin.fail()) {
            std::cin.clear();
            clearInputBuffer();
            std::cout << "Invalid input. Please enter a number." << std::endl;
            continue;
        }

        if (input >= min && input <= max) {
            clearInputBuffer();
            return input;
        } else {
            std::cout << "Input must be between " << min << " and " << max << "." << std::endl;
        }
    }
}

std::string InputHandler::getStringInput(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

void InputHandler::clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
