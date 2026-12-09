#pragma once
#include "ByteCode.h"
#include <filesystem>

namespace JitVM {
    // Десериализация .bvm в ProgramModule
    ByteCode::ProgramModule Deserialize(const std::filesystem::path& bvmPath);

    // Построчное (поинструкционное) JIT-выполнение под Windows x64
    int Run(const ByteCode::ProgramModule& mod);
}
