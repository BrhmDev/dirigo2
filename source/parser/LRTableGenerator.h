//
// Created by goeie on 11/18/2024.
//

#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG.h"


class LRTable {
    enum class ActionType {
        NONE,
        SHIFT,
        REDUCE,
        ACCEPT,
    };

    class Action {
    public:
        ActionType actionType;
        int value;

        [[nodiscard]] int getShift() const;
        [[nodiscard]] int getProduction() const;
    };

    struct entry {
    private:
        std::vector<Action> actions;
        std::vector<int> gotos;

    public:
        Action& action(int terminal);
        int& gotoVariable(int variable);
    };

public:
    std::vector<entry> entries;

    [[nodiscard]] int nrOfStates() const;
    Action getAction(int state, int terminal);
    int getJump(int state, int variable);
    void setAction(int state, Terminal terminal, int newState);
    void setSymbol(int state, Symbol symbol, int newState);

    void setReduction(int state, Terminal terminal, int productionIdx);

    void setReductions(int state, const std::set<Terminal> &terminals, int productionIdx);
};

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
    CFG cfg;
    LRTable lrTable;
    std::vector<LRState> states;
    int stateCount;
    std::vector<std::vector<int>> variableToProductions;
    std::vector<std::vector<int>> variableToLeftMostProductions;
    std::set<Variable> nullableVariables;

    std::vector<int> getLeftMostProductions(Symbol s);

    void getLeftMostProductionsRecursive(std::vector<int> &result, std::set<Variable> &variablesChecked, Symbol s);


    std::set<Terminal> first(int i, const std::vector<Symbol> &symbols, const std::set<Terminal> &defaultAhead);


    void
    first(int i, const std::vector<Symbol> &symbols, std::set<Terminal> &result,
          const std::set<Terminal> &defaultAhead);


    void closure(const LRProduction &production, std::set<LRProduction> &result);

    void closure(const std::set<LRProduction> &productions, std::set<LRProduction> &result);

    void generateState(int currentState, const LRState &stateID);

public:
    LRTable generateTable(CFG& cfg);
};


#endif //MB_PROJECT_LRTABLEGENERATOR_H
