#include <iostream>
#include "source/Lexer.h"
#include "source/FileReader.h"

int main() {
    std::string inputfile = "input/test.bb";
    FileReader reader(inputfile);
    reader.readFile();
    auto sourcecode = reader.getContent();

    Lexer lexer(sourcecode);
    auto tokens = lexer.tokenize();

    return 0;
}
