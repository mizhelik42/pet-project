#include "calc/Logger.hpp"
#include <fstream>
#include <iostream>

#if defined(HAS_SPDLOG)
#include <spdlog/spdlog.h>
#endif

static LogLevel g_level = Info;
static std::string g_file = "";

static int levelToNum(LogLevel l) {
    if (l == Debug) {return 0;}
    if (l == Info) {return 1;}
    if (l == Warning) {return 2;}
    return 3;
}

void Logger::init(LogLevel level, std::string filePath) {
    g_level = level;
    g_file = filePath;
}

static void writeMsg(LogLevel lvl, std::string tag, std::string msg) {
    if (levelToNum(lvl) < levelToNum(g_level)) {return;}

#if defined(HAS_SPDLOG)
    if (lvl == Debug) {spdlog::debug(msg);}
    else if (lvl == Info) {spdlog::info(msg);}
    else if (lvl == Warning) {spdlog::warn(msg);}
    else { spdlog::error(msg); }
#else
    std::cout << "[" << tag << "] " << msg << "\n";
#endif

    if (!g_file.empty()) {
        std::ofstream out(g_file, std::ios::app);
        if (out.is_open()) {
            out << "[" << tag << "] " << msg << "\n";
        }
    }
}

void Logger::debug(std::string msg) { writeMsg(Debug, "DEBUG", msg); }
void Logger::info(std::string msg)  { writeMsg(Info, "INFO", msg); }
void Logger::warn(std::string msg)  { writeMsg(Warning, "WARN", msg); }
void Logger::error(std::string msg) { writeMsg(Error, "ERROR", msg); }