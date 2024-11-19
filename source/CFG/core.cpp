#include <iostream>
#include <filesystem>
#include "CFG1.h"
#include "ParseTable.h"

using namespace std;

int main() {
    CFG1 cfg("C:/Users/arnok/CLionProjects/MB-project/input/CFG/CFG1.json");
    cfg.print();
    return 0;
}