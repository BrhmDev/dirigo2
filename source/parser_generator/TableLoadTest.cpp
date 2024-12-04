
#include "../FileReader.h"
#include "CFG/Grammar2JSON.h"
#include "LRTableGenerator.h"
#include "CFG/CFG.h"

void printTable(Grammar::CFG& cfg, LRTable& lrTable) {
    std::vector<std::string> terminalNames = cfg.terminalsValues;
    terminalNames.emplace_back("$");
    std::vector<std::string> variableNames= cfg.variableNames;
    variableNames.pop_back();
    lrTable.printTable(variableNames, terminalNames);
}

int main() {
    FileReader f("input/CFG/grammar.dgram");
    if (!f.readFile()) {
        return 1;
    }
    std::stringstream jsonStream;
    Grammar2JSON::convert(f.getContent(), jsonStream);
    Grammar::CFG cfg(jsonStream);

    LRTableGenerator tableGenerator;
    LRTable table = tableGenerator.generateTable(cfg);

    printTable(cfg, table);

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
