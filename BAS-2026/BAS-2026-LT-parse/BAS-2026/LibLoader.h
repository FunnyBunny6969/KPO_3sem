#pragma once
#include <string>
#include <vector>
#include <filesystem>
#include "LT.h"
#include "IT.h"
#include "Error.h"

namespace LibLoader {
    void ResolveImports(LT::LexTable& lexTable,
        IT::IdTable& idTable,
        const std::vector<std::string>& rawWords,
        const std::filesystem::path& sourceFilePath);
}
