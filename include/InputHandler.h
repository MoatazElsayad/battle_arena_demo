#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include <climits>
#include <string>

class InputHandler {
public:
    static int getIntInput(const std::string& prompt, int min = INT_MIN, int max = INT_MAX);
    static std::string getStringInput(const std::string& prompt);
    static void clearInputBuffer();

private:
    InputHandler() = delete; // Static class
};

#endif // INPUTHANDLER_H
