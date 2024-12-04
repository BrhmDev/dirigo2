
#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG/CFG.h"
#include "LRTable.h"
#include "CFG/CFG.h"


class LRTableGenerator {
    class LRProduction {
    public:
        int dotIdx;
        int production;
        std::set<Grammar::Terminal> lookAhead;

        bool operator==(const LRProduction& rhs) const;
        bool operator< (const LRProduction& rhs) const;
    };

    struct LRState {
        std::set<LRProduction> initialProductions; // every state can be uniquely identified by its initial productions


        bool operator==(const LRState& rhs) const;
    };

private:
    Grammar::CFG* cfg;
    LRTable lrTable;
    std::vector<LRState> states;
    int stateCount;
    std::vector<std::vector<int>> variableToProductions;
    std::set<Grammar::Variable> nullableVariables;

    std::map<Grammar::Variable, std::set<Grammar::Terminal>> firstTerminalMap;

    Grammar::Terminal endOfInput;
    Grammar::Variable augmentedStart;

    std::set<Grammar::Terminal> first(int i, const std::vector<Grammar::Symbol> &symbols, const std::set<Grammar::Terminal> &defaultAhead);


    void
    first(int i, const std::vector<Grammar::Symbol> &symbols, std::set<Grammar::Terminal> &result,
          const std::set<Grammar::Terminal> &defaultAhead);


    struct CompareExcludingLookAhead {
        bool operator()(const LRTableGenerator::LRProduction& a, const LRTableGenerator::LRProduction& b) const;
    };

    void closure(const LRProduction &production, std::set<LRProduction, CompareExcludingLookAhead> &result);

    std::set<LRProduction> closure(const std::set<LRProduction> &productions);

    void generateState(int currentState, const LRState &stateID);

    void precomputeFirst();

public:
    LRTable generateTable(Grammar::CFG& cfg);

    void printProduction(const LRProduction &production, std::ostream& stream);

    void printProductions(const std::set<LRProduction> &productions, std::ostream &stream);

    void printProductions(const std::vector<LRProduction> &productions, std::ostream stream);
};


#endif //MB_PROJECT_LRTABLEGENERATOR_H
