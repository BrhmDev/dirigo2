#include <algorithm>
#include "CFG/Grammar2JSON.h"
#include "LRTableGenerator.h"
#include "CFG/CFG.h"
#include "../program_utils.h"
#include "ReduceGenerator.h"


void printTable(Grammar::CFG& cfg, LRTable& lrTable) {
    std::vector<std::string> terminalNames = cfg.terminalsValues;
    terminalNames.emplace_back("$");
    std::vector<std::string> variableNames= cfg.variableNames;
    variableNames.pop_back();
    lrTable.printTable(variableNames, terminalNames);
}

void printEnums(std::vector<std::string>& variables, std::vector<std::string>& terminals, bool forceCaps) {
    std::cout << "Tokens: " << std::endl << std::endl;
    for (const auto &item: terminals) {
        std::string v = item.substr(1, item.length() - 2);
        if (forceCaps) std::transform(v.begin(), v.end(), v.begin(), ::toupper);
        std::cout << v + "," << std::endl;
    }
    std::cout << "END_OF_INPUT," << std::endl;


    std::cout << std::endl << "Vars: " << std::endl << std::endl;
    for (const auto &item: variables) {
        std::string v = item.substr(1, item.length() - 2);
        if (forceCaps) std::transform(v.begin(), v.end(), v.begin(), ::toupper);
        std::cout << v + "," << std::endl;
    }
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args = program_utils::getProgramArgs(argc, argv);

    if (args.empty()) {
        std::cerr << "Need path to dgram." << std::endl;
    }

    FileReader f(args[0]);
    if (!f.readFile()) {
        return 1;
    }

    std::stringstream jsonStream;
    std::string outPath = "source/dirigo_interpreter/parser/generatedReduce.cpp";
    std::vector<std::string> codeOnReduce;
    Grammar2JSON::convert(f.getContent(), jsonStream, codeOnReduce);

    ReduceGenerator gen{outPath};
    gen.generateOnReduce(codeOnReduce);

    Grammar::CFG cfg(jsonStream);

    printEnums(cfg.variableNames, cfg.terminalsValues, true);
    auto start = std::chrono::high_resolution_clock::now();
    LRTableGenerator tableGenerator;
    LRTable table = tableGenerator.generateTable(cfg);
    auto stop = std::chrono::high_resolution_clock::now();

    std::cout << std::endl << "Done! generated table in " << std::chrono::duration_cast<std::chrono::milliseconds>(stop - start).count() << "ms." << std::endl
        << "Table has: " << table.nrOfStates() << " states.";


    // printTable(cfg, table);


    std::ofstream outputFileStream;
    outputFileStream.open(
            args.size() >= 2 ? (args[1].ends_with('/') ? args[1] + "table.bin" : args[1]) : "table.bin",
            std::ios::out|std::ios::binary
            );
    table.save(outputFileStream);
    outputFileStream.close();
    return 0;
}