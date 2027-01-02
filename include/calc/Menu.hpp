#pragma once
#include "calc/CalculatorEngine.hpp"

class ConsoleMenu {
private:
    CalculatorEngine& engine_;
    void runMathMenu();
    void runStorageMenu();

public:
    ConsoleMenu(CalculatorEngine& engine) : engine_(engine) {}
    void run();
};