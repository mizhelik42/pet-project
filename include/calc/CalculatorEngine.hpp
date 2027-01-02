#pragma once
#include "calc/HistoryList.hpp"
#include "calc/Operations.hpp"
#include <map>
#include <set>
#include <string>
#include <vector>

class CalculatorEngine {
private:
    std::map<std::string, IOperation*> ops_;
    std::vector<CalculationRecord> history_;
    std::set<std::string> usedOperations_;
    DoublyLinkedList<CalculationRecord> customHistory_;

public:
    CalculatorEngine();
    ~CalculatorEngine();

    double runOperation(std::string opName, std::vector<double> args);
    std::vector<std::string> listOperationsSorted();
    bool hasUsedOperation(std::string opName);

    std::vector<CalculationRecord> history() {return history_;}
    int customHistorySize() {return customHistory_.size();}
    void printHistoryWithIterators();

    void saveText(std::string path);
    void loadText(std::string path);
    void saveBinary(std::string path);
    void loadBinary(std::string path);
};