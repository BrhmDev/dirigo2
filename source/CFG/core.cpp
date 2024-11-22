#include <iostream>
#include <filesystem>
#include "CFGWrapper.h"
#include "Grammar2JSON.h"

using namespace std;

static FilePath json_out = "input/CFG/syntax.json";

void generate_json(const FilePath& input_grammar) {
    FileReader reader{input_grammar};
    reader.readFile();
    auto content = reader.getContent();
    std::ofstream json_stream{json_out};
    Grammar2JSON::convert(content, json_stream);
}

int main() {
    CFGWrapper cfg{""};
    cfg.ll();
    cfg.toCNF();
    cfg.accepts("");
    return 0;
}