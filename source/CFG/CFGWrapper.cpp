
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
