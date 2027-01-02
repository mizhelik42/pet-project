#pragma once
#include "calc/Logger.hpp"
#include <string>
#include <vector>

struct CliOptions {
    LogLevel logLevel = Info;
    std::string logFile = "";
    std::string inputFile = "";
    bool binaryFormat = false;
    bool hasDirectOp = false;
    std::string directOp = "";
    std::vector<double> directArgs;
    bool showHelp = false;
};

CliOptions parseCliArgs(int argc, char* argv[]);