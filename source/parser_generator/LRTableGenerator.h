
#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG/CFG.h"
#include "LRTable.h"


class LRTableGenerator {
    class LRProduction {
    public:
        int dotIdx;
        int production;
        std::set<Terminal> lookAhead;

        bool operator==(const LRProduction& rhs) const;
        bool operator< (const LRProduction& rhs) const;
    };

    struct LRState {
        std::set<LRProduction> initialProductions; // every state can be uniquely identified by its initial productions


        bool operator==(const LRState& rhs) const;
    };

private:
    CFG* cfg;
    LRTable lrTable;
    std::vector<LRState> states;
    int stateCount;
    std::vector<std::vector<int>> variableToProductions;
    std::set<Variable> nullableVariables;

    std::map<Variable, std::set<Terminal>> firstTerminalMap;

    Terminal endOfInput;
    Variable augmentedStart;

    std::set<Terminal> first(int i, const std::vector<Symbol> &symbols, const std::set<Terminal> &defaultAhead);


    void
    first(int i, const std::vector<Symbol> &symbols, std::set<Terminal> &result,
          const std::set<Terminal> &defaultAhead);


    void closure(const LRProduction &production, std::set<LRProduction> &result);

    void closure(const std::set<LRProduction> &productions, std::set<LRProduction> &result);

    void generateState(int currentState, const LRState &stateID);

    void precomputeFirst();

    void printProduction(const LRProduction &production);

    void printProductions(const std::set<LRProduction> &productions);
public:
    LRTable generateTable(CFG& cfg);
};


#endif //MB_PROJECT_LRTABLEGENERATOR_H
