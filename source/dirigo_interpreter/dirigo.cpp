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

    Lexer lexer;

    LRParser parser(f.getContent());
    try {
        parser.loadTableFromFile(programDir/"table.bin");
    } catch (std::exception& e) {
        std::cerr << "Failed to load parsing table (table.bin).";
        return 1;
    }

    std::unique_ptr<MultiStatement> completeProgram;

    // load standard library
    try {
        FileReader stdFile((programDir/"standard_library.dg").string());
        if (stdFile.readFile()) {
            parser.parse(lexer.tokenize(stdFile.getContent()));
            completeProgram = parser.getAST();
        } else {
            std::cerr << "Cannot load standard library, standard library disabled.";
        }
    } catch (std::exception& e) {
        std::cerr << "Exception importing standard library, standard library disabled." << std::endl;
    }

    std::vector<Token> porgramTokens;
    try {
        porgramTokens = lexer.tokenize(f.getContent());
    } catch (std::exception& e) {
        std::cerr << "Dirigo lexer exception: " << std::endl << e.what();
        return 0;
    }

    try {
        parser.parse(porgramTokens);
    } catch (std::exception& e) {
        std::cerr << "Dirigo parsing exception: " << std::endl << e.what();
        return 0;
    }

    auto program = parser.getAST(); // program without standard library
    if (completeProgram == nullptr) {
        // run without std
        completeProgram = std::move(program);
    } else {
        completeProgram->statements.reserve(completeProgram->statements.size() + program->statements.size());
        for (auto &st : program->statements) {
            completeProgram->statements.push_back(std::move(st));
        }
    }

    Interpreter interpreter;
    try {
        interpreter.run(completeProgram);
        std::cout << std::endl << "Program finished.";
    } catch (std::exception& e) {
        std::cerr << std::endl << "Runtime exception : " << std::endl << e.what();
        return 0;
    }
    return 0;
}
