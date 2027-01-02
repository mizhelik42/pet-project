#pragma once
#include <string>

enum LogLevel {Debug, Info, Warning, Error};

class Logger {
public:
    static void init(LogLevel level, std::string filePath = "");
    static void debug(std::string msg);
    static void info(std::string msg);
    static void warn(std::string msg);
    static void error(std::string msg);
};