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
    {   ADD,      "+",    "ADD", 2,         {.binary = CalcAdd},    DiffAdd,    TexDumpAdd},              // USER!!!!!!!!!!!
    {   SUB,      "-",    "SUB", 2,         {.binary = CalcSub},    DiffSub,    TexDumpSub},              // DONT CHANGE THE ORDER!!!!!
    {   MUL,      "*",    "MUL", 2,         {.binary = CalcMul},    DiffMul,    TexDumpMul},              // GET THE FUCK OUT!!!!!!!!!!
    {   DIV,      "/",    "DIV", 2,         {.binary = CalcDiv},    DiffDiv,    TexDumpDiv},              // please
    {   POW,      "^",    "POW", 2,         {.binary =     pow},    DiffPow,    TexDumpPow},
    {   SIN,    "sin",    "SIN", 1,         {.unary  =     sin},    DiffSin,    TexDumpSin},
    {   COS,    "cos",    "COS", 1,         {.unary  =     cos},    DiffCos,    TexDumpCos},
    {   TAN,    "tan",    "TAN", 1,         {.unary  =     tan},    DiffTan,    TexDumpTan},
    {   COT,    "cot",    "COT", 1,         {.unary  = CalcCot},    DiffCot,    TexDumpCot},
    {    LN,     "ln",     "LN", 1,         {.unary  =     log},     DiffLn,     TexDumpLn},
    {ARCSIN, "arcsin", "ARCSIN", 1,         {.unary  =    asin}, DiffArcsin, TexDumpArcsin},
    {ARCCOS, "arccos", "ARCCOS", 1,         {.unary  =    acos}, DiffArccos, TexDumpArccos},
    {ARCTAN, "arctan", "ARCTAN", 1,         {.unary  =    atan}, DiffArctan, TexDumpArctan},
    {  SINH,   "sinh",   "SINH", 1,         {.unary  =    sinh},   DiffSinh,   TexDumpSinh},
    {  COSH,   "cosh",   "COSH", 1,         {.unary  =    cosh},   DiffCosh,   TexDumpCosh},
    {  TANH,   "tanh",   "TANH", 1,         {.unary  =    tanh},   DiffTanh,   TexDumpTanh}

};