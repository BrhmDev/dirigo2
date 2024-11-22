//
// Created by joachimverleysen on 11/21/24.
//


#ifndef MB_PROJECT_GRAMMAR2JSON_H
#define MB_PROJECT_GRAMMAR2JSON_H

#include <filesystem>
#include <fstream>
#include "types.h"
#include "json.hpp"
#include "../FileReader.h"


namespace fs = std::filesystem;

class Grammar2JSON {
    FilePath convert(std::string &content, std::ofstream &json_out);

    void processProduction(std::ofstream &json_out, std::string &production);



};
#endif //MB_PROJECT_GRAMMAR2JSON_H
