#include <iostream>
#include "source/dirigo_interpreter/Lexer.h"
#include "source/FileReader.h"

int main() {
    std::string inputfile = "input/example.dg";
    FileReader reader(inputfile);
    reader.readFile();
    auto sourcecode = reader.getContent();

    Lexer lexer(sourcecode);
    auto tokens = lexer.tokenize();

    return 0;
}
