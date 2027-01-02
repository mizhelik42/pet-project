#include "calc/CliArgs.hpp"
#include <cstdlib>
#include <iostream>

CliOptions parseCliArgs(int argc, char* argv[]) {
    CliOptions opts;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            opts.showHelp = true;
        } else if (arg == "--binary") {
            opts.binaryFormat = true;
        } else if (arg == "--input" && i + 1 < argc) {
            opts.inputFile = argv[++i];
        } else if (arg == "--log-file" && i + 1 < argc) {
            opts.logFile = argv[++i];
        } else if (arg == "--log-level" && i + 1 < argc) {
            std::string lvl = argv[++i];
            if (lvl == "debug") { opts.logLevel = Debug; }
            else if (lvl == "info") { opts.logLevel = Info; }
            else if (lvl == "warning") { opts.logLevel = Warning; }
            else if (lvl == "error") { opts.logLevel = Error; }
            else { std::cout << "Неизвестный уровень лога: " << lvl << "\n"; }
        } else if (arg == "--op" && i + 1 < argc) {
            opts.hasDirectOp = true;
            opts.directOp = argv[++i];
        } else if (arg == "--args") {
            while (i + 1 < argc && argv[i + 1][0] != '-') {
                opts.directArgs.push_back(std::atof(argv[++i]));
            }
        }
    }
    return opts;
}