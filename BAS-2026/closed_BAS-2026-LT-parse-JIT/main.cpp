#include <iostream>
#include <windows.h>
#include <filesystem>
#include "JitVM.h"

int main(int argc, char* argv[]) {
    setlocale(LC_CTYPE, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try {
        std::filesystem::path bvmPath;

        if (argc >= 2) {
            std::string arg = argv[1];
            // Поддерживаем и формат -in:путь.bvm (как в лабах), и просто путь.bvm
            if (arg.rfind("-in:", 0) == 0) {
                bvmPath = arg.substr(4);
            }
            else {
                bvmPath = arg;
            }
        }
        else {
            std::cout << "Введите путь к файлу .bvm: ";
            std::string inputPath;
            std::getline(std::cin, inputPath);
            if (!inputPath.empty() && inputPath.front() == '"') inputPath.erase(0, 1);
            if (!inputPath.empty() && inputPath.back() == '"') inputPath.pop_back();
            bvmPath = inputPath;
        }

        ByteCode::ProgramModule mod = JitVM::Deserialize(bvmPath);
        int exitCode = JitVM::Run(mod);

        std::cout << "\n[BAS-JIT] Программа завершена с кодом: " << exitCode << std::endl;
        return exitCode;
    }
    catch (const std::exception& e) {
        std::cerr << "\n[BAS-JIT ERROR] " << e.what() << std::endl;
        return -1;
    }
}
