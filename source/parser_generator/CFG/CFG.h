#ifndef MB_CFG_H
#define MB_CFG_H


#include <string>
#include <set>
#include <map>
#include <list>
#include <vector>
#include <cstdint>

namespace Grammar {

    using Variable = uint16_t;
    using Terminal = uint16_t;

    enum class SymbolType {
        TERMINAL,
        VARIABLE
    };

    struct Symbol {
        SymbolType type;
        int value;

        bool operator==(const Symbol& rhs) const;
        bool operator<(const Symbol& rhs) const;
    };

    struct Production {

        Variable variable;
        std::vector<Symbol> body;

        [[nodiscard]] std::string bodyAsString() const;
    };

    class CYKTable {
        std::map<std::pair<int, int>, std::set<std::string>> table;

    public:
        std::set<std::string>& get(int i, int j);

        void print(int size);
    };

    class CFG {
    public:
        explicit CFG(std::iostream &jsonStream);

        std::vector<std::string> variableNames; // used for printing
        std::vector<std::string> terminalsValues; // used for printing

        std::vector<Production> productions;
        int startVariable;

        [[maybe_unused]] CFG(const std::vector<std::string> &variables, const std::vector<std::string> &terminals,
            const std::vector<Production> &productions, const std::string &start);

        void print();

        // bool accepts(const std::string &str);

        [[nodiscard]] size_t variableCount() const;

        [[nodiscard]] size_t terminalCount() const;

        int addVarialbe(const std::string& name);
        int addProduction(const Production& p);

        std::string getSymbolName(Symbol s);

    // CYKTable calculateCYK(const std::string &str);
        std::string getVariableName(Variable v);

        std::string getTerminalName(Terminal t);
    private:
        static void printCommaSeparatedList(std::vector<std::string>& list);

        Variable getVariable(const std::string& name);

        Terminal getTerminal(const std::string& name);

    };
}


#endif //MB_CFG_H
