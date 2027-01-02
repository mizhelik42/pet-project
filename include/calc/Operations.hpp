#pragma once
#include <string>
#include <vector>

struct CalculationRecord {
    std::string operation;
    std::vector<double> operands;
    double result = 0;
};

class IOperation {
public:
    virtual ~IOperation() {}
    virtual std::string name() = 0;
    virtual std::string category() = 0;
    virtual int arity() = 0;
    virtual double execute(std::vector<double> args) = 0;
};

class CalcOperation : public IOperation {
private:
    std::string name_;
    std::string category_;

public:
    CalcOperation(std::string n, std::string c);
    std::string name() override;
    std::string category() override;
};

class BinaryOperation : public CalcOperation {
public:
    enum Kind {Add, Sub, Mul, Div, Pow};

private:
    Kind kind_;

public:
    BinaryOperation(Kind k);
    int arity() override {return 2;}
    double execute(std::vector<double> args) override;
};

class UnaryOperation : public CalcOperation {
public:
    enum Kind {
        Sqrt, Abs,
        Ln, Log10, Log2,
        Sin, Cos, Tan, Cot, Sec, Csc,
        Asin, Acos, Atan, Acot, Asec, Acsc,
        Sinh, Cosh, Tanh, Coth, Sech, Csch
    };

private:
    Kind kind_;

public:
    UnaryOperation(Kind k);
    int arity() override {return 1;}
    double execute(std::vector<double> args) override;
};