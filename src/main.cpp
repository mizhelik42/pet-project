#include "calc/CalculatorEngine.hpp"
#include "calc/CliArgs.hpp"
#include "calc/Logger.hpp"
#include "calc/Menu.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    CliOptions opts = parseCliArgs(argc, argv);
    Logger::init(opts.logLevel, opts.logFile);

    if (opts.showHelp) {
        std::cout << "Usage: calculator [--op name --args a b] [--input file [--binary]] [--log-file path]\n";
        return 0;
    }

    CalculatorEngine engine;
    if (!opts.inputFile.empty()) {
        if (opts.binaryFormat) { engine.loadBinary(opts.inputFile); }
        else { engine.loadText(opts.inputFile); }
        Logger::info("Загружен файл " + opts.inputFile);
    }

    if (opts.hasDirectOp) {
        double res = engine.runOperation(opts.directOp, opts.directArgs);
        std::cout << res << "\n";
        return 0;
    }

    ConsoleMenu menu(engine);
    menu.run();
    return 0;
}