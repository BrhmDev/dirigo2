
#include "CFGWrapper.h"

void CFGWrapper::toCNF() {
    cfg.toCNF();
}

bool CFGWrapper::accepts(const std::string &input) {
    return cfg.accepts(input);
}

void CFGWrapper::ll() {
    cfg1.ll();
}

void CFGWrapper::print() {
    cfg.print();
}

FilePath CFGWrapper::_parseConfig2JSON(const std::string &inputfile) {
    throw std::logic_error("This function is not implemented yet.");

    // Generate a temporary JSON file
        //std::filesystem

    // Convert the config file to json

    // Return the filepath of the JSON file

}
