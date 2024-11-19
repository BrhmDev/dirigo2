#include <iostream>
#include <filesystem>
#include "CFGWrapper.h"

using namespace std;

int main() {
    CFGWrapper cfg("");
    cfg.ll();
    cfg.toCNF();
    cfg.accepts("");
    return 0;
}