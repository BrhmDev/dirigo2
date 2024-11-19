//
// Created by arnok on 29/09/2024.
//

#ifndef MB_TOI_CFG_H
#define MB_TOI_CFG_H
#include <string>
#include <vector>
#include <set>
#include <iostream>
#include <fstream>
#include "json.hpp"

class CFG {
    std::set<std::string> V = {"BINDIGIT", "S"};
    std::set<std::string> T = {"0", "1", "a", "b"};
    std::vector<std::pair<std::string, std::vector<std::string>>> P = {
            {"BINDIGIT", {"0"}},
            {"BINDIGIT", {"1"}},
            {"S", {}},
            {"S", {"a", "S" ,"b" ,"BINDIGIT"}}
    };
    std::string S = "S";
public:
    CFG();

    CFG(const std::set<std::string> &v, const std::set<std::string> &t,
        const std::vector<std::pair<std::string, std::vector<std::string>>> &p, const std::string &s);

    CFG(const std::string& inputFile);

    void print();

    void toCNF();

    bool accepts(const std::string& input);

private:
    // for toCNF:
    void findNullables(std::set<std::string>& nullables);
    void findUnitPairs(std::set<std::pair<std::string, std::string>>& unitpairs);
    void findGenerators(std::set<std::string>& generators);
    void findReachables(std::set<std::string>& reachables);
    void generateSubrules(const std::vector<std::string>& startSet, const std::set<std::string>& nullables, std::set<std::vector<std::string>>& subsets, std::vector<std::string> currentSet = {}, int index = 0);
    void _findUnitPairs(std::set<std::pair<std::string, std::string>>& unitpairs);
    void deleteUselessSymbols(std::set<std::string> usefulSymbols);
    void breakRule(std::pair<std::string, std::vector<std::string>> rule, std::vector<std::pair<std::string, std::vector<std::string>>>& result, int index = 0);
    void printSet(const std::set<std::string> &input);
    // for CYK:
    std::vector<std::vector<std::set<std::string>>> CYKtable; // a vector of columns, with each column having sets of elements
    void fillTable(int rowCounter = 0);
    std::set<std::string> findRules(const std::set<std::string>& set1, const std::set<std::string>& set2);
    void printTable();
};


#endif