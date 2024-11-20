
#ifndef MB_PROJECT_CFGWRAPPER_H
#define MB_PROJECT_CFGWRAPPER_H

#include "CFG.h"
#include "CFG1.h"


class CFGWrapper {
private:
    CFG cfg; // CNF, CYK and print
    CFG1 cfg1; // ll

public:
    explicit CFGWrapper(const std::string& inputfile) : cfg(inputfile), cfg1(inputfile){}

    CFGWrapper() = default;

    static FilePath _parseConfig2JSON(const std::string& inputfile);

    void toCNF();

    bool accepts(const std::string& input);

    void ll();

    void print();
};


#endif //MB_PROJECT_CFGWRAPPER_H
