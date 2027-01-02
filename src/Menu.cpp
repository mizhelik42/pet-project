#include "calc/Menu.hpp"
#include "calc/Logger.hpp"
#include <iostream>
#include <string>
#include <vector>

static void clearCin() {
    std::cin.clear();
    std::cin.ignore(10000, '\n');
}

static int readInt(std::string prompt) {
    while (true) {
        std::cout << prompt;
        int x = 0;
        if (std::cin >> x) { return x; }
        clearCin();
        std::cout << "Введите целое число!\n";
    }
}

static double readDouble(std::string prompt) {
    while (true) {
        std::cout << prompt;
        double x = 0;
        if (std::cin >> x) { return x; }
        clearCin();
        std::cout << "Введите число!\n";
    }
}

void ConsoleMenu::runMathMenu() {
    while (true) {
        std::cout << "\n[Вычисления]\n";
        std::cout << "1. Бинарная (add, sub, mul, div, pow)\n";
        std::cout << "2. Унарная (sqrt, abs, ln, log10, log2, sin, cos, tan, cot, sec, csc, asin, acos, atan, acot, asec, acsc, sinh, cosh, tanh, coth, sech, csch)\n";
        std::cout << "3. Показать историю\n";
        std::cout << "0. Назад\n";
        int choice = readInt("> ");
        if (choice == 0) { return; }

        if (choice == 1) {
            std::string op;
            std::cout << "Операция: ";
            std::cin >> op;
            double a = readDouble("a = ");
            double b = readDouble("b = ");
            std::vector<double> args;
            args.push_back(a);
            args.push_back(b);
            double res = engine_.runOperation(op, args);
            Logger::info("Операция " + op);
            std::cout << "Результат: " << res << "\n";
        } else if (choice == 2) {
            std::string op;
            std::cout << "Операция: ";
            std::cin >> op;
            double x = readDouble("x = ");
            std::vector<double> args;
            args.push_back(x);
            double res = engine_.runOperation(op, args);
            Logger::info("Операция " + op);
            std::cout << "Результат: " << res << "\n";
        } else if (choice == 3) {
            engine_.printHistoryWithIterators();
        } else {
            std::cout << "Нет такого пункта\n";
        }
    }
}

void ConsoleMenu::runStorageMenu() {
    while (true) {
        std::cout << "\n[Файлы]\n";
        std::cout << "1. Сохранить txt\n";
        std::cout << "2. Загрузить txt\n";
        std::cout << "3. Сохранить bin\n";
        std::cout << "4. Загрузить bin\n";
        std::cout << "0. Назад\n";
        int choice = readInt("> ");
        if (choice == 0) { return; }

        std::string path;
        std::cout << "Путь: ";
        std::cin >> path;

        if (choice == 1) { engine_.saveText(path); }
        else if (choice == 2) { engine_.loadText(path); }
        else if (choice == 3) { engine_.saveBinary(path); }
        else if (choice == 4) { engine_.loadBinary(path); }
        else { std::cout << "Нет такого пункта\n"; }
        Logger::info("Файл: " + path);
    }
}

void ConsoleMenu::run() {
    while (true) {
        std::cout << "\n=== Калькулятор ===\n";
        std::cout << "1. Вычисления\n";
        std::cout << "2. Файлы\n";
        std::cout << "0. Выход\n";
        int choice = readInt("> ");
        if (choice == 0) {
            Logger::info("Выход");
            return;
        }
        if (choice == 1) { runMathMenu(); }
        else if (choice == 2) { runStorageMenu(); }
        else { std::cout << "Неизвестный пункт\n"; }
    }
}