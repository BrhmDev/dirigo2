#ifndef MB_PROJECT_PROGUTILS_H
#define MB_PROJECT_PROGUTILS_H

#include <vector>
#include <filesystem>

namespace program_utils {
    std::vector<std::string> getProgramArgs(int argc, char* argv[]);

    std::filesystem::path GetExeDirectory();
}

#endif //MB_PROJECT_PROGUTILS_H
