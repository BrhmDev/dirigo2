#include "Lexer.h"
#include "../FileReader.h"
#include "parser/LALRParser.h"
#include "../GetExeDirectory.hpp"

std::vector<std::string> getProgramArgs(int argc, char* argv[]) {
    std::vector<std::string> programArgs;
    programArgs.reserve(argc);
    for (int i = 1; i < argc; ++i) {
        programArgs.emplace_back(argv[i]);
    }
    return programArgs;
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args = getProgramArgs(argc, argv);
    auto programDir = GetExeDirectory();

    if (args.size() < 1) {
        std::cerr << "Must provide path to dirigo file.";
        return 1;
    }
    std::string filePath = args[0];
    FileReader f(filePath);
    if (!f.readFile()) {
        std::cerr << "Cannot read file.";
        return 1;
    }
    Lexer lexer(f.getContent());
    auto tokens = lexer.tokenize();

    LALRParser parser;

    auto tablePath = programDir.append("table.bin");
    parser.loadTableFromFile(tablePath);
    parser.parse(tokens);
}
