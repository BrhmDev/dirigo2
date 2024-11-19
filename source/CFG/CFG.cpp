//
// Created by arnok on 29/09/2024.
//

#include "CFG.h"
#include <algorithm>

CFG::CFG() = default;


void CFG::print() {
    // temporarily solution to sorting:
    std::vector<std::pair<std::string, std::string>> rulesToPrint;
    for (auto &rule: P){
        std::string ruleBody = "`";
        for (auto symbol = rule.second.begin(); symbol != rule.second.end(); symbol++){
            if (symbol == rule.second.end()-1){
                ruleBody += *symbol;
            } else{
                ruleBody += *symbol + " ";
            }
        }
        ruleBody += "`";
        rulesToPrint.emplace_back(rule.first, ruleBody);
    }
    std::stable_sort(rulesToPrint.begin(), rulesToPrint.end());

    std::cout << std::endl << "V = {";
    for (auto it = V.begin(); it != V.end(); it++){
        if (it != V.begin()){
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "}" << std::endl;
    std::cout << "T = {";
    for (auto it = T.begin(); it != T.end(); it++){
        if (it != T.begin()){
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "}" << std::endl;
    std::cout << "P = {" << std::endl;
    for (auto & rule : rulesToPrint){
        std::string ruleBody = rule.second;
        std::cout << "\t" << rule.first << " -> ";
        for (auto ruleElem = ruleBody.begin(); ruleElem != ruleBody.end(); ruleElem++){
            if (ruleElem == ruleBody.end()-1){
                std::cout << *ruleElem << std::endl;
            }else{
                std::cout << *ruleElem;
            }
        }
    }
    std::cout << "}" << std::endl;
    std::cout << "S = " << S << std::endl;
}

CFG::CFG(const std::string &inputFile) {
    std::ifstream input(inputFile);
    nlohmann::json j;
    input >> j;
    V.clear();
    for (const auto &item: j["Variables"]){
        V.emplace(item);
    };
    T.clear();
    for (const auto &item: j["Terminals"]){
        T.emplace(item);
    };
    P.clear();
    for (const auto &item: j["Productions"]){
        P.emplace_back(item["head"], item["body"]);
    }
    S = j["Start"];
}

CFG::CFG(const std::set<std::string> &v, const std::set<std::string> &t,
         const std::vector<std::pair<std::string, std::vector<std::string>>> &p, const std::string &s) : V(v), T(t),
                                                                                                         P(p), S(s) {}

void CFG::toCNF() {
    std::cout << "Original CFG:" << std::endl;
    print();
    std::cout << std::endl << "-------------------------------------" << std::endl << std::endl;

    // Eliminating epsilon productions:
    std::cout << " >> Eliminating epsilon productions" << std::endl << "  Nullables are ";
    std::vector<std::pair<std::string, std::vector<std::string>>> newP = P;
    std::set<std::string> nullables;
    findNullables(nullables);
    printSet(nullables);
    for (auto & rule : newP){
        std::vector<std::string> ruleBody = rule.second;
        if (ruleBody.empty()){
            P.erase(std::remove(P.begin(), P.end(), rule), P.end());
            continue;
        }
        std::set<std::vector<std::string>> subrules;
        generateSubrules(ruleBody, nullables, subrules);
        for (const auto &subrule: subrules){
            if (subrule != ruleBody && not subrule.empty()){
                P.emplace_back(rule.first, subrule);
            }
        }
    }
    std::cout << std::endl << "  Created " << P.size() << " productions, original had " << newP.size() << std::endl;
    print();

    // Eliminating unit pairs:
    std::cout << std::endl << " >> Eliminating unit pairs" << std::endl;
    std::vector<std::pair<std::string, std::vector<std::string>>> newRules;
    std::set<std::pair<std::string, std::string>> unitpairs;
    findUnitPairs(unitpairs);
    int unitCount = 0;
    for (auto rule = P.begin(); rule != P.end();){
        std::vector<std::string> ruleBody = rule->second;
        if (ruleBody.size() == 1 && V.find(ruleBody[0]) != V.end()){
            rule = P.erase(rule);
            unitCount++;
            continue;
        }
        rule++;
    }
    std::cout << "  Found " << unitCount << " unit productions" << std::endl;
    std::cout << "  Unit pairs: {";
    for (auto unitpair = unitpairs.begin(); unitpair != unitpairs.end(); unitpair++){
        std::string first = unitpair->first; std::string second = unitpair->second;
        if (unitpair != unitpairs.begin()){
            std::cout << ", ";
        }
        std::cout << "(" << first << ", " << second << ")";
        for (const auto &rule: P){
            if (rule.first == second){
                newRules.emplace_back(first, rule.second);
            }
        }
    }
    std::cout << "}" << std::endl;
    std::cout << "  Created " << newRules.size() << " new productions, original had " << P.size()+unitCount << std::endl;
    P = newRules;
    print();

    // Eliminating useless symbols:
    std::cout << std::endl << " >> Eliminating useless symbols" << std::endl;
    int originalTsize = T.size(); int originalPsize = P.size(); int originalVsize = V.size();
    // Generators:
    std::set<std::string> generators;
    findGenerators(generators);
    deleteUselessSymbols(generators);
    std::cout << "  Generating symbols: "; printSet(generators); std::cout << std::endl;
    // Reachables:
    std::set<std::string> reachables;
    findReachables(reachables);
    deleteUselessSymbols(reachables);
    std::cout << "  Reachable symbols: "; printSet(reachables); std::cout << std::endl;
    // Useful symbols:
    std::set<std::string> usefulSymbols;
    std::set_intersection(generators.begin(), generators.end(), reachables.begin(), reachables.end(), std::inserter(usefulSymbols, usefulSymbols.begin()));
    std::cout << "  Useful symbols: "; printSet(usefulSymbols); std::cout << std::endl;
    std::cout << "  Removed " << originalTsize+originalVsize-usefulSymbols.size() << " variables, " << originalTsize-T.size() << " terminals and " << originalPsize-P.size() << " productions" << std::endl;
    print();

    // Replace terminals in bad bodies:
    std::cout << std::endl << " >> Replacing terminals in bad bodies" << std::endl;
    originalPsize = P.size();
    std::set<std::string> newvars;
    std::map<std::string, std::string> terminalRules; // a reverse map: terminal -> variable
    for (const auto &rule: P){
        std::vector<std::string> ruleBody = rule.second;
        if (ruleBody.size() == 1 && T.find(ruleBody[0]) != T.end()){
            terminalRules.emplace(ruleBody[0], rule.first);
        }
    }
    for (auto &rule: P){
        std::vector<std::string> ruleBody = rule.second;
        for (auto i = 0; i != ruleBody.size(); i++){
            std::string symbol = ruleBody[i];
            if (terminalRules.find(symbol) != terminalRules.end() && ruleBody.size() > 1){
                rule.second[i] = terminalRules[symbol];
            }else if (T.find(symbol) != T.end() && ruleBody.size() > 1){
                std::string newVar = "_"+symbol;
                terminalRules.emplace(symbol, newVar);
                V.emplace(newVar); newvars.emplace(newVar);
                P.push_back({newVar, {symbol}});
                rule.second[i] = terminalRules[symbol];
            }
        }
    }
    std::cout << "  Added " << newvars.size() << " new variables: "; printSet(newvars); std::cout << std::endl;
    std::cout << "  Created " << P.size() << " new productions, original had " << originalPsize << std::endl;
    print();

    // Break rules up in rules of max size 2:
    std::vector<std::pair<std::string, std::vector<std::string>>> result;
    originalVsize = V.size();
    int breakCount = 0;
    for (auto rule = P.begin(); rule != P.end();){
        std::vector<std::string> ruleBody = rule->second;
        if (ruleBody.size() > 2){
            breakRule(*rule, result);
            rule = P.erase(rule);
            breakCount++;
            continue;
        }
        rule++;
    }
    for (const auto &newRule: result){
        P.emplace_back(newRule);
    }
    std::cout << std::endl << " >> Broke " << breakCount << " bodies, added " << V.size()-originalVsize << " new variables" << std::endl;
    std::cout << ">>> Result CFG:" << std::endl;
    print();
}

void CFG::findNullables(std::set<std::string> &nullables){
    std::set<std::string> newNullables;
    for (const auto &rule: P){
        std::vector<std::string> ruleBody = rule.second;
        bool isNullable = true;
        for (const auto &symbol: ruleBody){
            if (nullables.find(symbol) == nullables.end()){
                isNullable = false;
            }
        }
        if (isNullable){
            newNullables.emplace(rule.first);
        }
    }
    if (nullables != newNullables){
        nullables = newNullables;
        findNullables(nullables);
    }
}

void CFG::generateSubrules(const std::vector<std::string> &startSet, const std::set<std::string>& nullables, std::set<std::vector<std::string>>& subsets, std::vector<std::string> currentSet, int index) {
    if (index == startSet.size()){
        subsets.emplace(currentSet);
        return;
    }
    if (nullables.find(startSet[index]) == nullables.end()) {
        currentSet.push_back(startSet[index]);
    }
    generateSubrules(startSet, nullables, subsets, currentSet, index + 1);
    if (nullables.find(startSet[index]) != nullables.end()) {
        currentSet.push_back(startSet[index]);
    }
    generateSubrules(startSet, nullables, subsets, currentSet, index + 1);
    currentSet.pop_back();
}

void CFG::findUnitPairs(std::set<std::pair<std::string, std::string>> &unitpairs) {
    for (const auto &rule: P){
        std::vector<std::string> ruleBody = rule.second;
        if (ruleBody.size() == 1 && V.find(ruleBody[0]) != V.end()){
            unitpairs.emplace(rule.first, ruleBody[0]);
        }
    }
    _findUnitPairs(unitpairs);
    for (const auto &var: V){
        unitpairs.emplace(var, var);
    }
}

void CFG::_findUnitPairs(std::set<std::pair<std::string, std::string>> &unitpairs) {
    std::set<std::pair<std::string, std::string>> newUnitpairs = unitpairs;
    for (const auto &unitpair: unitpairs){
        for (const auto &testpair: unitpairs){
            if (unitpair.second == testpair.first){ // transitivity
                newUnitpairs.emplace(unitpair.first, testpair.second);
            }
        }
    }
    if (newUnitpairs != unitpairs){
        unitpairs = newUnitpairs;
        _findUnitPairs(unitpairs);
    }
}

void CFG::findGenerators(std::set<std::string> &generators) {
    for (const auto &terminal: T){
        generators.emplace(terminal);
    }
    std::set<std::string> newGenerators = generators;
    for (const auto &rule: P){
        std::vector<std::string> ruleBody = rule.second;
        bool isGenerator = true;
        for (const auto &symbol: ruleBody){
            if (newGenerators.find(symbol) == newGenerators.end()){
                isGenerator = false;
            }
        }
        if (isGenerator){
            generators.emplace(rule.first);
        }
    }
    if (generators != newGenerators){
        findGenerators(generators);
    }
}

void CFG::findReachables(std::set<std::string> &reachables) {
    reachables.emplace(S);
    std::set<std::string> newReachables = reachables;
    for (const auto &rule: P){
        if (newReachables.find(rule.first) != newReachables.end()){
            for (const auto &symbol: rule.second){
                reachables.emplace(symbol);
            }
        }
    }
    if (reachables != newReachables){
        findReachables(reachables);
    }
}

void CFG::deleteUselessSymbols(std::set<std::string> usefulSymbols) {
    std::vector<std::pair<std::string, std::vector<std::string>>> rules = P;
    for (auto &rule: rules) {
        std::vector<std::string> ruleBody = rule.second;
        if (usefulSymbols.find(rule.first) == usefulSymbols.end()) {
            P.erase(std::remove(P.begin(), P.end(), rule), P.end());
            continue;
        }
        for (const auto &symbol: ruleBody) {
            if (usefulSymbols.find(symbol) == usefulSymbols.end()) {
                P.erase(std::remove(P.begin(), P.end(), rule), P.end());
                break;
            }
        }
    }
    for (auto terminal = T.begin();
         terminal != T.end();) { // if a terminal or a variable is not used anymore, it gets removed
        bool isUsed = false;
        for (const auto &rule: P) {
            for (const auto &symbol: rule.second) {
                if (symbol == *terminal) {
                    isUsed = true;
                }
            }
        }
        if (not isUsed) {
            terminal = T.erase(terminal);
            continue;
        }
        terminal++;
    }
    for (auto var = V.begin(); var != V.end();){
        bool isUsed = false;
        for (const auto &rule: P) {
            if (rule.first == *var){
                isUsed = true;
            }
        }
        if (not isUsed) {
            var = V.erase(var);
            continue;
        }
        var++;
    }
}

void CFG::breakRule(std::pair<std::string, std::vector<std::string>> rule, std::vector<std::pair<std::string, std::vector<std::string>>>& result, int index) {
    std::string ruleVar = rule.first;
    std::vector<std::string> ruleBody = rule.second;
    std::string newVar;
    if (ruleBody.size() == index+2){
        newVar = ruleBody[index+1];
        result.push_back({ruleVar, {ruleBody[index], newVar}});
        return;
    }else{
        for (int i = 1; i++;){
            newVar = ruleVar+"_"+std::to_string(i);
            if (V.find(newVar) == V.end()){
                break;
            }
        }
        result.push_back({ruleVar, {ruleBody[index], newVar}});
        rule.first = newVar;
        V.emplace(newVar);
        index++;
        breakRule(rule, result, index);
    }
}

void CFG::printSet(const std::set<std::string> &input) {
    std::cout << "{";
    for (auto it = input.begin(); it != input.end(); it++){
        if (it != input.begin()){
            std::cout << ", ";
        }
        std::cout << *it;
    }
    std::cout << "}";
}

bool CFG::accepts(const std::string& input) {
    if (input.size() == 1){
        std::string symbolStr; symbolStr.push_back(input[0]);
        for (const auto &rule: P){
            if (rule.second[0] == symbolStr && rule.first == S){
                std::cout << "true" << std::endl;
                return true;
            }
        }
        std::cout << "false" << std::endl;
        return false;
    }
    for (int i = 0; i < input.size(); i++){
        CYKtable.emplace_back();
        for (int j = 0; j < input.size()-i; j++){
            CYKtable[i].emplace_back();
        }
        std::string symbolStr; symbolStr.push_back(input[i]);
        std::set<std::string> resultSet;
        for (const auto &rule: P){
            std::vector<std::string> ruleBody = rule.second;
            if (ruleBody[0] == symbolStr){
                resultSet.emplace(rule.first);
            }
        }
        CYKtable[i][0] = resultSet;
    }
    fillTable();
    printTable();
    std::set<std::string> result = CYKtable[0][CYKtable[0].size()-1];
    if (result.find(S) != result.end()){
        CYKtable.clear();
        std::cout << "true" << std::endl;
        return true;
    }
    CYKtable.clear();
    std::cout << "false" << std::endl;
    return false;
}

void CFG::fillTable(int rowCounter) {
    for (int i = 0; i < CYKtable[rowCounter].size()-1; i++){ //i = 1
        int j = i+rowCounter+1; //j = 3
        for (int k = i; k < j; k++){ // X11, X23 OR X12, X33
            std::set<std::string> set1 = CYKtable[i][k-i];
            std::set<std::string> set2 = CYKtable[k+1][j-(k+1)];
            for (const auto &ruleHead: findRules(set1, set2)){
                CYKtable[i][j-i].emplace(ruleHead);
            }
        }
    }
    if (rowCounter+2 < CYKtable.size()){
        fillTable(rowCounter+1);
    }
}

std::set<std::string> CFG::findRules(const std::set<std::string> &set1, const std::set<std::string> &set2) {
    std::set<std::string> result = {};
    for (const auto &rule: P){
        for (const auto &symbol1: set1){
            for (const auto &symbol2: set2){
                std::vector<std::string> combination = {symbol1, symbol2};
                if (rule.second == combination){
                    result.emplace(rule.first);
                }
            }
        }
    }
    return result;
}

void CFG::printTable() {
    int j = 1;
    for (int i = CYKtable[0].size()-1; i >= 0; i--){
        for (int v = 0; v < j; v++){
            std::cout << "|"; printSet(CYKtable[v][i]); std::cout << "\t";
        }
        std::cout << "|" << std::endl;
        j++;
    }
}

