#include "Lexer.h"
#include "../FileReader.h"
#include "parser/LRParser.h"
#include "../program_utils.h"
#include "Interpreter.h"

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

    std::unique_ptr<MultiStatement> programRoot = parser.getAST();
   //  std::cout << "Printing AST:" << std::endl;
   //  programRoot->print();
   //  std::cout << "===================" << std::endl << std::endl;

   //  std::cout << "Interpreting..." << std::endl;
   //  Interpreter interpreter;
   //  interpreter.run(programRoot);
    return 0;
}
