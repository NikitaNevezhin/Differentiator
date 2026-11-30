#include "op_table.h"

#include <assert.h>

#include "../utils/FloatTools.h"
#include "../utils/PrintColor.h"

#include "../diff/diff.h"
#include "../diff/dsl.h"

#include "../diff/tex_dump.h"

#include "op_calc.h"
#include "op_diff.h"
#include "op_tex.h"

// USER! (and future Nikita who will do smth here)
// If you wanna add a new operation, remember to:
// 1) Add op_code in enum OpType in tree/tree.h
// 2) Add CalcOp  in op_calc.cpp
// 3) Add DiffOp  in op_diff.cpp
// 4) ADd TexOp   in op_tex.cpp
// and your command will be ready to be used

const OpInfo OP_TABLE[TOTAL_OPS] =
{   
    {   ADD,      "+",    "ADD",        "+", 2,   ADD_PRIOR,         {.binary = CalcAdd},    DiffAdd,      TexDumpAdd},              // USER!!!!!!!!!!!
    {   SUB,      "-",    "SUB",        "-", 2,   ADD_PRIOR,         {.binary = CalcSub},    DiffSub,      TexDumpSub},              // DONT CHANGE THE ORDER!!!!!
    {   MUL,      "*",    "MUL",   "\\cdot", 2,   MUL_PRIOR,         {.binary = CalcMul},    DiffMul,      TexDumpMul},              // GET THE FUCK OUT!!!!!!!!!!
    {   DIV,      "/",    "DIV",   "\\frac", 2,   MUL_PRIOR,         {.binary = CalcDiv},    DiffDiv,      TexDumpDiv},              // please
    {   POW,      "^",    "POW",        "^", 2,   POW_PRIOR,         {.binary =     pow},    DiffPow,      TexDumpPow},
    {   SIN,    "sin",    "SIN",    "\\sin", 1, UNARY_PRIOR,         {.unary  =     sin},    DiffSin,    TexDumpUnary},
    {   COS,    "cos",    "COS",    "\\cos", 1, UNARY_PRIOR,         {.unary  =     cos},    DiffCos,    TexDumpUnary},
    {   TAN,    "tan",    "TAN",    "\\tan", 1, UNARY_PRIOR,         {.unary  =     tan},    DiffTan,    TexDumpUnary},
    {   COT,    "cot",    "COT",    "\\cot", 1, UNARY_PRIOR,         {.unary  = CalcCot},    DiffCot,    TexDumpUnary},
    {    LN,     "ln",     "LN",     "\\ln", 1, UNARY_PRIOR,         {.unary  =     log},     DiffLn,    TexDumpUnary},
    {ARCSIN, "arcsin", "ARCSIN", "\\arcsin", 1, UNARY_PRIOR,         {.unary  =    asin}, DiffArcsin,    TexDumpUnary},
    {ARCCOS, "arccos", "ARCCOS", "\\arccos", 1, UNARY_PRIOR,         {.unary  =    acos}, DiffArccos,    TexDumpUnary},
    {ARCTAN, "arctan", "ARCTAN", "\\arctan", 1, UNARY_PRIOR,         {.unary  =    atan}, DiffArctan,    TexDumpUnary},
    {  SINH,   "sinh",   "SINH",   "\\sinh", 1, UNARY_PRIOR,         {.unary  =    sinh},   DiffSinh,    TexDumpUnary},
    {  COSH,   "cosh",   "COSH",   "\\cosh", 1, UNARY_PRIOR,         {.unary  =    cosh},   DiffCosh,    TexDumpUnary},
    {  TANH,   "tanh",   "TANH",   "\\tanh", 1, UNARY_PRIOR,         {.unary  =    tanh},   DiffTanh,    TexDumpUnary},
    {   EXP,    "exp",    "EXP",    "\\exp", 1, UNARY_PRIOR,         {.unary  =     exp},    DiffExp,    TexDumpUnary},
    {  SQRT,   "sqrt",   "SQRT",   "\\sqrt", 1, UNARY_PRIOR,         {.unary  =    sqrt},   DiffSqrt,    TexDumpUnary}
};