#pragma once
#include "LT.h"
#include "IT.h"
#include "Out.h"
#include <string>
#include <vector>

namespace CodeGen {

    class Generator {
    public:
        Generator(const LT::LexTable& lt, const IT::IdTable& it, Out::OUT& out);
        void Generate();

    private:
        struct LoopLabels {
            std::string startLabel;
            std::string endLabel;
            int braceDepth;
        };

        const LT::LexTable& lt_;
        const IT::IdTable& it_;
        Out::OUT& out_;
        int labelCounter_ = 0;

        std::string NewLabel(const std::string& prefix);
        std::string GetMasmVarName(int idxTI) const;
        std::string GetMasmFuncName(int idxTI) const;

        int FindCloseParen(int openPos, int limit) const;
        int FindSemicolon(int pos) const;
        IT::IDDATATYPE GetExprType(int from, int to) const;

        void EmitHeader();
        void EmitDataSection();
        void EmitCodeSection();
        void EmitFunction(int& pos, bool isMain);

        // Рекурсивная генерация выражений по диапазону лексем [from, to)
        void EmitExpr(int from, int to);
        void EmitComparison(int from, int to);
        void EmitAddSubOr(int from, int to);
        void EmitMulDivAnd(int from, int to);
        void EmitUnary(int from, int to);
        void EmitPrimary(int from, int to);
    };

    void Run(const LT::LexTable& lt, const IT::IdTable& it, Out::OUT& out);

} // namespace CodeGen
