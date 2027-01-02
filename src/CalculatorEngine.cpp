#include "calc/CalculatorEngine.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>

CalculatorEngine::CalculatorEngine() {
    ops_["add"] = new BinaryOperation(BinaryOperation::Add);
    ops_["sub"] = new BinaryOperation(BinaryOperation::Sub);
    ops_["mul"] = new BinaryOperation(BinaryOperation::Mul);
    ops_["div"] = new BinaryOperation(BinaryOperation::Div);
    ops_["pow"] = new BinaryOperation(BinaryOperation::Pow);

    ops_["sqrt"] = new UnaryOperation(UnaryOperation::Sqrt);
    ops_["abs"]  = new UnaryOperation(UnaryOperation::Abs);

    ops_["ln"]    = new UnaryOperation(UnaryOperation::Ln);
    ops_["log10"] = new UnaryOperation(UnaryOperation::Log10);
    ops_["log2"]  = new UnaryOperation(UnaryOperation::Log2);

    ops_["sin"] = new UnaryOperation(UnaryOperation::Sin);
    ops_["cos"] = new UnaryOperation(UnaryOperation::Cos);
    ops_["tan"] = new UnaryOperation(UnaryOperation::Tan);
    ops_["cot"] = new UnaryOperation(UnaryOperation::Cot);
    ops_["sec"] = new UnaryOperation(UnaryOperation::Sec);
    ops_["csc"] = new UnaryOperation(UnaryOperation::Csc);

    ops_["asin"] = new UnaryOperation(UnaryOperation::Asin);
    ops_["acos"] = new UnaryOperation(UnaryOperation::Acos);
    ops_["atan"] = new UnaryOperation(UnaryOperation::Atan);
    ops_["acot"] = new UnaryOperation(UnaryOperation::Acot);
    ops_["asec"] = new UnaryOperation(UnaryOperation::Asec);
    ops_["acsc"] = new UnaryOperation(UnaryOperation::Acsc);

    ops_["sinh"] = new UnaryOperation(UnaryOperation::Sinh);
    ops_["cosh"] = new UnaryOperation(UnaryOperation::Cosh);
    ops_["tanh"] = new UnaryOperation(UnaryOperation::Tanh);
    ops_["coth"] = new UnaryOperation(UnaryOperation::Coth);
    ops_["sech"] = new UnaryOperation(UnaryOperation::Sech);
    ops_["csch"] = new UnaryOperation(UnaryOperation::Csch);
}

CalculatorEngine::~CalculatorEngine() {
    for (auto it = ops_.begin(); it != ops_.end(); ++it) {
        delete it->second;
    }
}

double CalculatorEngine::runOperation(std::string opName, std::vector<double> args) {
    if (ops_.find(opName) == ops_.end()) {
        std::cout << "Нет такой операции: " << opName << "\n";
        return 0;
    }
    double res = ops_[opName]->execute(args);
    CalculationRecord rec;
    rec.operation = opName;
    rec.operands = args;
    rec.result = res;
    history_.push_back(rec);
    customHistory_.pushBack(rec);
    usedOperations_.insert(opName);
    return res;
}

std::vector<std::string> CalculatorEngine::listOperationsSorted() {
    std::vector<std::string> names;
    for (auto it = ops_.begin(); it != ops_.end(); ++it) {
        names.push_back(it->first);
    }
    std::sort(names.begin(), names.end());
    return names;
}

bool CalculatorEngine::hasUsedOperation(std::string opName) {
    return std::find(usedOperations_.begin(), usedOperations_.end(), opName) != usedOperations_.end();
}

void CalculatorEngine::printHistoryWithIterators() {
    std::for_each(history_.begin(), history_.end(), [](CalculationRecord r) {
        std::cout << r.operation << "(";
        for (int i = 0; i < (int)r.operands.size(); i++) {
            if (i > 0) { std::cout << ", "; }
            std::cout << r.operands[i];
        }
        std::cout << ") = " << r.result << "\n";
    });
}

void CalculatorEngine::saveText(std::string path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        std::cout << "Ошибка открытия файла\n";
        return;
    }
    out << history_.size() << "\n";
    for (int i = 0; i < (int)history_.size(); i++) {
        out << history_[i].operation << " " << history_[i].operands.size();
        for (int j = 0; j < (int)history_[i].operands.size(); j++) {
            out << " " << history_[i].operands[j];
        }
        out << " " << history_[i].result << "\n";
    }
}

void CalculatorEngine::loadText(std::string path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        std::cout << "Ошибка открытия файла\n";
        return;
    }
    int count = 0;
    in >> count;
    history_.clear();
    customHistory_.clear();
    usedOperations_.clear();
    for (int i = 0; i < count; i++) {
        CalculationRecord r;
        int argc = 0;
        in >> r.operation >> argc;
        for (int j = 0; j < argc; j++) {
            double v = 0;
            in >> v;
            r.operands.push_back(v);
        }
        in >> r.result;
        history_.push_back(r);
        customHistory_.pushBack(r);
        usedOperations_.insert(r.operation);
    }
}

void CalculatorEngine::saveBinary(std::string path) {
    std::ofstream out(path, std::ios::binary);
    if (!out.is_open()) {
        std::cout << "Ошибка открытия бинарного файла\n";
        return;
    }
    int count = (int)history_.size();
    out.write((char*)&count, sizeof(count));
    for (int i = 0; i < count; i++) {
        int len = (int)history_[i].operation.size();
        out.write((char*)&len, sizeof(len));
        out.write(history_[i].operation.c_str(), len);
        int argc = (int)history_[i].operands.size();
        out.write((char*)&argc, sizeof(argc));
        for (int j = 0; j < argc; j++) {
            double v = history_[i].operands[j];
            out.write((char*)&v, sizeof(v));
        }
        double res = history_[i].result;
        out.write((char*)&res, sizeof(res));
    }
}

void CalculatorEngine::loadBinary(std::string path) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        std::cout << "Ошибка открытия бинарного файла\n";
        return;
    }
    int count = 0;
    in.read((char*)&count, sizeof(count));
    history_.clear();
    customHistory_.clear();
    usedOperations_.clear();
    for (int i = 0; i < count; i++) {
        CalculationRecord r;
        int len = 0;
        in.read((char*)&len, sizeof(len));
        r.operation.resize(len);
        in.read(&r.operation[0], len);
        int argc = 0;
        in.read((char*)&argc, sizeof(argc));
        for (int j = 0; j < argc; j++) {
            double v = 0;
            in.read((char*)&v, sizeof(v));
            r.operands.push_back(v);
        }
        in.read((char*)&r.result, sizeof(r.result));
        history_.push_back(r);
        customHistory_.pushBack(r);
        usedOperations_.insert(r.operation);
    }
}