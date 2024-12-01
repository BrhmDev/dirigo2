#include "CFG/Grammar2JSON.h"
#include "LRTableGenerator.h"


void printTable(CFG& cfg, LRTable& lrTable) {
    std::vector<std::string> terminalNames = cfg.terminalsValues;
    terminalNames.emplace_back("$");
    std::vector<std::string> variableNames= cfg.variableNames;
    variableNames.pop_back();
    lrTable.printTable(variableNames, terminalNames);
}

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

    printTable(cfg, table);


    return 0;
}