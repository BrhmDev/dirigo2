#include "program_utils.h"

std::vector<std::string> program_utils::getProgramArgs(int argc, char* argv[]) {
    std::vector<std::string> programArgs;
    programArgs.reserve(argc);
    for (int i = 1; i < argc; ++i) {
        programArgs.emplace_back(argv[i]);
    }
    return programArgs;
}

#ifdef _WIN32
#include <windows.h>
#else
#include <linux/limits.h>
#include <unistd.h>
#endif

// Cross-platform way to get directory of current exe
// sourced from: https://stackoverflow.com/a/70052837
std::filesystem::path program_utils::GetExeDirectory()
{
#ifdef _WIN32
    // Windows specific
    wchar_t szPath[MAX_PATH];
    GetModuleFileNameW( NULL, szPath, MAX_PATH );
#else
    // Linux specific
    char szPath[PATH_MAX];
    ssize_t count = readlink( "/proc/self/exe", szPath, PATH_MAX );
    if( count < 0 || count >= PATH_MAX )
        return {}; // some error
    szPath[count] = '\0';
#endif
    return std::filesystem::path{ szPath }.parent_path() / ""; // to finish the folder path with (back)slash
}
