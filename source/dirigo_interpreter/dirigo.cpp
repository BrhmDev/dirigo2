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
    Lexer lexer(f.getContent());
    auto tokens = lexer.tokenize();

    LRParser parser(f.getContent());

    auto tablePath = programDir.append("table.bin");
    parser.loadTableFromFile(tablePath);

    parser.parse(tokens);

    std::cout << "Interpreting..." << std::endl;
    Interpreter interpreter;
    interpreter.run(parser.getAST());
    return 0;
}
