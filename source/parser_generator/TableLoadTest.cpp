
#include "../FileReader.h"
#include "CFG/Grammar2JSON.h"
#include "LRTableGenerator.h"
#include "CFG.h"

int main() {
    FileReader f("input/CFG/grammar.txt");
    if (!f.readFile()) {
        return 1;
    }
    std::stringstream jsonStream;
    Grammar2JSON::convert(f.getContent(), jsonStream);
    Grammar::CFG cfg(jsonStream);

    LRTableGenerator tableGenerator;
    LRTable table = tableGenerator.generateTable(cfg);


    std::ofstream outputFileStream;
    outputFileStream.open("table.bin", std::ios::out|std::ios::binary);
    table.save(outputFileStream);
    outputFileStream.close();


    // import table
    std::ifstream inputFileStream;
    inputFileStream.open("table.bin", std::ios::in|std::ios::binary);
    LRTable loadedTable = LRTable::load(inputFileStream);
    inputFileStream.close();
    return 0;
}
