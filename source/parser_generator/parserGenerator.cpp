#include <algorithm>
#include "CFG/Grammar2JSON.h"
#include "LRTableGenerator.h"
#include "CFG/CFG.h"
#include "../program_utils.h"

void generateOnReduce(std::vector<std::string>& code, const std::string& outPath){
    std::vector<std::string> includes;

    std::ifstream inFile(outPath);
    if (!inFile) {
        std::cerr << "Could not find output file to generate OnReduce." << std::endl;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.find("#include") != std::string::npos || line.find("using") != std::string::npos) {
            includes.push_back(line + "\n");
        }
    }
    inFile.close();

    std::ofstream outFile(outPath);
    if (!outFile) {
        std::cerr << "Could not find output file to generate OnReduce." << std::endl;
    }
    outFile << "\n";
    for (const auto &include: includes){
        outFile << include;
    }
    outFile << "\n";
    outFile << "ParseFrame* OnReduce(int production, const std::vector<ParseFrame*>& frames) {\n"
            << "\tParseFrame* newFrame;\n"
            << "\tswitch (production) {\n";

    for (int i = 0; i < code.size(); ++i) {
        std::string ruleCode = code[i];
        if (ruleCode.empty() || !ruleCode.find("create_node")) {
            continue; // Error?
        }
        size_t label = ruleCode.find('(')+1;
        outFile << "\t\tcase " + std::to_string(i) + ":\n"
                << "\t\t\tnewFrame->node = PARSER::createNode(LABEL::"
                << ruleCode.substr(label, ruleCode.find(',')-label) + ", ";

        size_t pos = 0;
        size_t loopCount = 0;
        while ((pos = ruleCode.find('$', pos)) != std::string::npos) {
            pos++;
            if (std::isdigit(ruleCode[pos])){
                outFile << "frames[" + ruleCode.substr(pos, 1) + "]->node";
                if (loopCount != 3) {
                    outFile << ", ";
                }
                loopCount++;
            }
        }
        while (loopCount < 4){
            outFile << "nullptr";
            if (loopCount != 3) {
                outFile << ", ";
            }
            loopCount++;
        }
        outFile << ");\n";
        outFile << "\t\t\tbreak;\n";
    }

    outFile << "\t\tdefault:\n"
            << "\t\t\tbreak;\n"
            << "\t}\n"
            << "\treturn newFrame;\n"
            << "}\n";
    outFile.close();
}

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
    std::vector<std::string> codeOnReduce = {"$$ = create_node(FUNCTION_CALL, $1, $3, NULL, NULL)", "$$ = create_node(FUNCTION_CALL, $1, $2, $3, NULL)"};
    Grammar2JSON::convert(f.getContent(), jsonStream);

    generateOnReduce(codeOnReduce, outPath);

    Grammar::CFG cfg(jsonStream);

    printEnums(cfg.variableNames, cfg.terminalsValues, true);
    LRTableGenerator tableGenerator;
    LRTable table = tableGenerator.generateTable(cfg);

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