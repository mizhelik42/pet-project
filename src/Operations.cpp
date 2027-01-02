#include "calc/Operations.hpp"
#include <cmath>
#include <iostream>

namespace {
const double PI = 3.14159265358979323846;
const double TWO_PI = 2.0 * PI;
const double EPS = 1e-12;

bool isNearZero(double v) {
    return std::fabs(v) < EPS;
}

double wrapTwoPi(double x) {
    double r = std::fmod(x, TWO_PI);
    if (r > PI) {
        r -= TWO_PI;
    }
    if (r < -PI) {
        r += TWO_PI;
    }
    return r;
}

// Ряд Тейлора для sin(x): x - x^3/3! + x^5/5! - ...
double taylorSin(double x) {
    x = wrapTwoPi(x);
    double term = x;
    double sum = term;
    for (int n = 1; n <= 25; n++) {
        term *= -x * x / ((2.0 * n) * (2.0 * n + 1.0));
        sum += term;
        if (std::fabs(term) < 1e-15) {
            break;
        }
    }
    return sum;
}

// Ряд Тейлора для cos(x): 1 - x^2/2! + x^4/4! - ...
double taylorCos(double x) {
    x = wrapTwoPi(x);
    double term = 1.0;
    double sum = term;
    for (int n = 1; n <= 25; n++) {
        term *= -x * x / ((2.0 * n - 1.0) * (2.0 * n));
        sum += term;
        if (std::fabs(term) < 1e-15) {
            break;
        }
    }
    return sum;
}

// Ряд Тейлора для ln(x) 
double taylorLn(double x) {
    double u = (x - 1.0) / (x + 1.0);
    double u2 = u * u;
    double term = u;
    double sum = 0.0;
    for (int k = 0; k < 200; k++) {
        sum += term / (2 * k + 1);
        term *= u2;
        if (std::fabs(term) < 1e-15) {
            break;
        }
    }
    return 2.0 * sum;
}

// Ряд Тейлора для arctan(x)
double taylorAtan(double x) {
    if (x > 1.0) {
        return PI / 2.0 - taylorAtan(1.0 / x);
    }
    if (x < -1.0) {
        return -PI / 2.0 - taylorAtan(1.0 / x);
    }
    double term = x;
    double sum = 0.0;
    for (int k = 0; k < 200; k++) {
        sum += term / (2 * k + 1);
        term *= -x * x;
        if (std::fabs(term) < 1e-15) {
            break;
        }
    }
    return sum;
}

double taylorSinh(double x) {
    double term = x;
    double sum = term;
    for (int n = 1; n <= 25; n++) {
        term *= (x * x) / ((2.0 * n) * (2.0 * n + 1.0));
        sum += term;
        if (std::fabs(term) < 1e-15) {
            break;
        }
    }
    return sum;
}

double taylorCosh(double x) {
    double term = 1.0;
    double sum = term;
    for (int n = 1; n <= 25; n++) {
        term *= (x * x) / ((2.0 * n - 1.0) * (2.0 * n));
        sum += term;
        if (std::fabs(term) < 1e-15) {
            break;
        }
    }
    return sum;
}
}

CalcOperation::CalcOperation(std::string n, std::string c) {
    name_ = n;
    category_ = c;
}

std::string CalcOperation::name() { return name_; }
std::string CalcOperation::category() { return category_; }

BinaryOperation::BinaryOperation(Kind k) : CalcOperation("bin", "arithmetic") {
    kind_ = k;
}

double BinaryOperation::execute(std::vector<double> args) {
    if (args.size() != 2) {
        std::cout << "Нужно 2 числа\n";
        return 0;
    }
    double a = args[0];
    double b = args[1];
    if (kind_ == Add) {
        return a + b;
    }
    if (kind_ == Sub) {
        return a - b;
    }
    if (kind_ == Mul) {
        return a * b;
    }
    if (kind_ == Div) {
        if (b == 0) {
            std::cout << "Ошибка: деление на ноль\n";
            return 0;
        }
        return a / b;
    }
    if (kind_ == Pow) {
        return std::pow(a, b);
    }
    return 0;
}

UnaryOperation::UnaryOperation(Kind k) : CalcOperation("un", "scientific") {
    kind_ = k;
}

double UnaryOperation::execute(std::vector<double> args) {
    if (args.size() != 1) {
        std::cout << "Нужно 1 число\n";
        return 0;
    }
    double x = args[0];

    if (kind_ == Sqrt) {
        if (x < 0) {
            std::cout << "Ошибка: корень из отрицательного числа\n";
            return 0;
        }
        return std::sqrt(x);
    }
    if (kind_ == Abs) {
        return std::fabs(x);
    }
    if (kind_ == Ln) {
        if (x <= 0.0) {
            std::cout << "Ошибка: ln определён только для x > 0\n";
            return 0;
        }
        return taylorLn(x);
    }
    if (kind_ == Log10) {
        if (x <= 0.0) {
            std::cout << "Ошибка: log10 определён только для x > 0\n";
            return 0;
        }
        return taylorLn(x) / taylorLn(10.0);
    }
    if (kind_ == Log2) {
        if (x <= 0.0) {
            std::cout << "Ошибка: log2 определён только для x > 0\n";
            return 0;
        }
        return taylorLn(x) / taylorLn(2.0);
    }

    // Тригонометрия через ряды Тейлора 
    if (kind_ == Sin) {
        return taylorSin(x);
    }
    if (kind_ == Cos) {
        return taylorCos(x);
    }
    if (kind_ == Tan) {
        double c = taylorCos(x);
        if (isNearZero(c)) {
            std::cout << "Ошибка: тангенс не определён в этой точке\n";
            return 0;
        }
        return taylorSin(x) / c;
    }
    if (kind_ == Cot) {
        double s = taylorSin(x);
        if (isNearZero(s)) {
            std::cout << "Ошибка: котангенс не определён в этой точке\n";
            return 0;
        }
        return taylorCos(x) / s;
    }
    if (kind_ == Sec) {
        double c = taylorCos(x);
        if (isNearZero(c)) {
            std::cout << "Ошибка: секанс не определён в этой точке\n";
            return 0;
        }
        return 1.0 / c;
    }
    if (kind_ == Csc) {
        double s = taylorSin(x);
        if (isNearZero(s)) {
            std::cout << "Ошибка: косеканс не определён в этой точке\n";
            return 0;
        }
        return 1.0 / s;
    }

    // Обратные тригонометрические 
    if (kind_ == Asin) {
        if (x < -1.0 || x > 1.0) {
            std::cout << "Ошибка: arcsin определён только на [-1, 1]\n";
            return 0;
        }
        return std::asin(x);
    }
    if (kind_ == Acos) {
        if (x < -1.0 || x > 1.0) {
            std::cout << "Ошибка: arccos определён только на [-1, 1]\n";
            return 0;
        }
        return std::acos(x);
    }
    if (kind_ == Atan) {
        return taylorAtan(x);
    }
    if (kind_ == Acot) {
        if (isNearZero(x)) {
            return PI / 2.0;
        }
        return taylorAtan(1.0 / x) + (x < 0.0 ? PI : 0.0);
    }
    if (kind_ == Asec) {
        if (std::fabs(x) < 1.0) {
            std::cout << "Ошибка: arcsec определён только при |x| >= 1\n";
            return 0;
        }
        return std::acos(1.0 / x);
    }
    if (kind_ == Acsc) {
        if (std::fabs(x) < 1.0) {
            std::cout << "Ошибка: arccsc определён только при |x| >= 1\n";
            return 0;
        }
        return std::asin(1.0 / x);
    }

    // Гиперболические функции
    if (kind_ == Sinh) {
        return taylorSinh(x);
    }
    if (kind_ == Cosh) {
        return taylorCosh(x);
    }
    if (kind_ == Tanh) {
        double ch = taylorCosh(x);
        if (isNearZero(ch)) {
            return 0;
        }
        return taylorSinh(x) / ch;
    }
    if (kind_ == Coth) {
        double sh = taylorSinh(x);
        if (isNearZero(sh)) {
            std::cout << "Ошибка: coth не определён при x = 0\n";
            return 0;
        }
        return taylorCosh(x) / sh;
    }
    if (kind_ == Sech) {
        double ch = taylorCosh(x);
        if (isNearZero(ch)) {
            return 0;
        }
        return 1.0 / ch;
    }
    if (kind_ == Csch) {
        double sh = taylorSinh(x);
        if (isNearZero(sh)) {
            std::cout << "Ошибка: csch не определён при x = 0\n";
            return 0;
        }
        return 1.0 / sh;
    }

    return 0;
}   