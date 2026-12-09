#pragma once
#include <cstdint>
#include <vector>
#include <string>

namespace ByteCode {

    // Магическая сигнатура бинарного файла байт-кода ("BVM1")
    constexpr uint32_t BVM_MAGIC = 0x314D5642;
    constexpr uint16_t BVM_VERSION = 1;

    // Типы данных в виртуальной машине
    enum class ValueType : uint8_t {
        SHORT = 1,
        CHAR = 2,
        STR = 3
    };

    // Система команд стековой виртуальной машины BAS-VM
    enum class OpCode : uint8_t {
        NOP = 0x00,

        // Работа с памятью и стеком вычислений
        PUSH_CONST = 0x01,  // operand1 = индекс в пуле констант (число/символ/строка)
        PUSH_LOCAL = 0x02,  // operand1 = локальный слот в текущем кадре вызова (для рекурсии!)
        POP_LOCAL = 0x03,  // operand1 = локальный слот в текущем кадре вызова
        PUSH_GLOB = 0x04,  // operand1 = индекс глобальной переменной (переменные main)
        POP_GLOB = 0x05,  // operand1 = индекс глобальной переменной

        // Арифметика и унарные операции (снимают 1 или 2 значения со стека, кладут результат)
        ADD = 0x10,  // a + b
        SUB = 0x11,  // a - b
        MUL = 0x12,  // a * b
        DIV = 0x13,  // a / b (с проверкой деления на 0!)
        NEG = 0x14,  // -a

        // Побитовые операции (&&, ||, ~)
        BIT_AND = 0x15,  // a & b
        BIT_OR = 0x16,  // a | b
        BIT_NOT = 0x17,  // ~a

        // Операции сравнения (кладут 1 или 0 на стек)
        CMP_EQ = 0x20,  // ==
        CMP_NE = 0x21,  // !=
        CMP_LT = 0x22,  // <
        CMP_GT = 0x23,  // >
        CMP_LE = 0x24,  // <=
        CMP_GE = 0x25,  // >=

        // Управление потоком выполнения и функции
        JMP = 0x30,  // operand1 = индекс инструкции в массиве кода
        JZ = 0x31,  // снять верх стека; если == 0 -> прыгнуть на operand1
        CALL = 0x32,  // operand1 = индекс функции в таблице функций (пользовательской)
        CALL_EXT = 0x33,  // operand1 = индекс внешней функции в таблице импорта
        RET = 0x34,  // возврат из функции (результат остается на вершине стека)

        // Ввод / Вывод (Runtime)
        PRINT = 0x40,  // operand1 = ValueType (SHORT, CHAR, STR); снимает значение со стека
        INPUT = 0x41,  // operand1 = ValueType (SHORT, CHAR); кладет считанное значение на стек

        HALT = 0xFF   // Завершение программы (код возврата на вершине стека)
    };

    // Фиксированная 8-байтная инструкция (удобно читать/писать и смотреть в hex-дампе!)
#pragma pack(push, 1)
    struct Instruction {
        OpCode op;          // 1 байт: код операции
        uint8_t flags;      // 1 байт: зарезервировано / тип
        uint16_t reserved;  // 2 байта: выравнивание
        int32_t operand;    // 4 байта: индекс константы, слота, функции или адрес перехода
    };

    // Заголовок бинарного файла .bvm (24 байта)
    struct FileHeader {
        uint32_t magic;         // BVM_MAGIC ("BVM1")
        uint16_t version;       // BVM_VERSION (1)
        uint16_t entryFuncIdx;  // Индекс функции main в таблице функций
        uint32_t constCount;    // Количество констант в пуле
        uint32_t globalCount;   // Количество глобальных переменных (переменных main)
        uint32_t funcCount;     // Количество пользовательских функций
        uint32_t extCount;      // Количество импортированных функций из библиотек
        uint32_t codeCount;     // Количество инструкций байт-кода
    };
#pragma pack(pop)

    // Описание пользовательской функции (для создания стекового фрейма при CALL)
    struct FuncDescriptor {
        std::string name;       // Имя функции (для отладки/трассировки)
        uint32_t entryIp;       // Начальный индекс инструкции в массиве code
        uint16_t paramCount;    // Количество параметров (слоты 0 .. paramCount-1)
        uint16_t localCount;    // Всего локальных слотов (параметры + локальные переменные)
    };

    // Описание внешней библиотечной функции (из import 'StdLib';)
    struct ExtFuncDescriptor {
        std::string libPath;    // Путь к .lib / .dll
        std::string basName;    // Имя в языке BAS (например, "pow")
        std::string mangledName;// Декорированное имя (например, "_bas_s_pow_s_s")
        ValueType retType;
        std::vector<ValueType> paramTypes;
    };

    // Элемент пула констант
    struct ConstantEntry {
        ValueType type;
        int32_t intVal = 0;     // Для SHORT и CHAR
        std::string strVal;     // Для STR
    };

    // Полный образ скомпилированного модуля в памяти
    struct ProgramModule {
        uint16_t entryFuncIdx = 0;
        std::vector<ConstantEntry> constants;
        std::vector<ValueType> globals;
        std::vector<FuncDescriptor> functions;
        std::vector<ExtFuncDescriptor> externals;
        std::vector<Instruction> code;
    };
}
