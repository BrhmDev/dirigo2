
#include "CFGWrapper.h"
#include "../FileReader.h"
#include <iostream>
#include <filesystem>
#include <fstream>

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

namespace fs = std::filesystem;

