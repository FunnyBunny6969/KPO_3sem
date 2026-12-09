#pragma once
#include "LT.h"
#include "IT.h"
#include "ByteCode.h"
#include "Log.h"
#include <filesystem>

namespace ByteCodeGen {
    void Serialize(const ByteCode::ProgramModule& mod, const std::filesystem::path& outPath);
    void DumpHexListing(const std::filesystem::path& bvmPath, Log::LOG& log);
    void DumpDisasm(const ByteCode::ProgramModule& mod, Log::LOG& log);
    void Run(const LT::LexTable& lt, const IT::IdTable& it,
             const std::filesystem::path& sourcePath, Log::LOG& log);
}
