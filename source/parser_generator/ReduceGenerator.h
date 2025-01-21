//
// Created by arnok on 21/01/2025.
//

#ifndef MB_PROJECT_SOURCE_PARSER_GENERATOR_REDUCEGENERATOR_H_
#define MB_PROJECT_SOURCE_PARSER_GENERATOR_REDUCEGENERATOR_H_

#include <string>
#include <iostream>
#include <vector>
#include <fstream>

class ReduceGenerator {
    std::string outPath;

public:
    explicit ReduceGenerator(const std::string &out_path);

    void generateOnReduce(const std::vector<std::string>& code);
};

#endif // MB_PROJECT_SOURCE_PARSER_GENERATOR_REDUCEGENERATOR_H_
