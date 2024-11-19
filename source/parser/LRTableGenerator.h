//
// Created by goeie on 11/18/2024.
//

#ifndef MB_PROJECT_LRTABLEGENERATOR_H
#define MB_PROJECT_LRTABLEGENERATOR_H


#include <vector>
#include "CFG.h"


class LRTable {
    enum class actionType {
        SHIFT,
        REDUCE
    };
    class Action {
    private:
        int value;
    public:
        actionType actionType;

        [[nodiscard]] int getShift() const;
        [[nodiscard]] int getProduction() const;
    };

    struct entry {
    private:
        std::vector<Action> actions;
        std::vector<int> jumps;

    public:
        Action action(int terminal);
        int jump(int variable);
    };
    std::vector<entry> entries;

    [[nodiscard]] int nrOfStates() const;
    Action getAction(int state, int terminal);
    int getJump(int state, int variable);
};

class LRTableGenerator {
    class StateProduction {
    public:
        int dotIdx;
        int production;
        std::vector<Terminal> lookAhead;

        bool operator==(const StateProduction& rhs) const;
    };

    struct LRState {
        std::vector<StateProduction> productions;


        bool operator==(const LRState& rhs) const;
    };

    using LRTransitionTable = std::map<LRState, std::vector<std::pair<Symbol, LRState>>>;

    CFG cfg;
    LRTransitionTable transitionTable;
    std::vector<LRState> states;
    int stateCount;
    std::vector<std::vector<Production>> variableToProductions;
    std::vector<std::vector<Production>> variableToLeftMostProductions;

    LRTable generateTable(CFG& cfg);

    void generateTable(int state);

    void
    getLeftMostProductionsRecursive(std::vector<Production> &result, std::set<Variable> &variablesChecked, Symbol s);

    std::vector<Production> getLeftMostProductions(Symbol s);
};


#endif //MB_PROJECT_LRTABLEGENERATOR_H
