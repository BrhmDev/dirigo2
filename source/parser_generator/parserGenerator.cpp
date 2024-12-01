#include "CFG/Grammar2JSON.h"
#include "LRTableGenerator.h"

int main() {
    FileReader f("input/CFG/grammar.txt");
    if (!f.readFile()) {
        return 0;
    }
    std::stringstream jsonStream;
    Grammar2JSON::convert(f.getContent(), jsonStream);
    CFG cfg(jsonStream);

    LRTableGenerator tableGenerator;
    LRTable table = tableGenerator.generateTable(cfg);

    return 1;
}