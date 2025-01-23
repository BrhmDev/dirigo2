#include "../FileReader.h"
#include "../program_utils.h"
#include "Interpreter.h"
#include "Lexer.h"
#include "parser/LRParser.h"

int main(int argc, char* argv[]) {
    std::vector<std::string> args = program_utils::getProgramArgs(argc, argv);
    auto programDir = program_utils::GetExeDirectory();

    if (args.empty()) {
        std::cerr << "Must provide path to dirigo file.";
        return 1;
    }
    std::string filePath = args[0];
    FileReader f(filePath);
    if (!f.readFile()) {
        std::cerr << "Cannot read file.";
        return 1;
    }
    std::vector<Token> tokens;
    try {
        Lexer lexer(f.getContent());
        tokens = lexer.tokenize();
    } catch (std::exception& e) {
        std::cerr << "Dirigo lexer exception: " << std::endl << e.what();
        return 0;
    }

    LRParser parser(f.getContent());

    auto tablePath = programDir.append("table.bin");
    parser.loadTableFromFile(tablePath);

    try {
        parser.parse(tokens);
    } catch (std::exception& e) {
        std::cerr << "Dirigo parsing exception: " << std::endl << e.what();
        return 0;
    }

    Interpreter interpreter;

    try {
        interpreter.run(parser.getAST());
        std::cout << std::endl << "Program finished.";
    } catch (std::exception& e) {
        std::cerr << std::endl << "Runtime exception : " << std::endl << e.what();
        return 0;
    }
    return 0;
}
