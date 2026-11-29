#ifndef OP_TABLE_H

#define OP_TABLE_H

#include "../tree/tree.h"

typedef double (*UnaryCalcFunc)(double);

typedef double (*BinaryCalcFunc)(double, double);

typedef Node*  (*DiffFunc)(const Node*, VarIdx);

typedef int    (*TexDumpFunc)(FILE*, Node*);

union CalcFunc
{
    UnaryCalcFunc  unary;
    BinaryCalcFunc binary;
};

enum OpPriority
{
    NO_PARENS_PRIOR, // for numerator, denuminotar, power, general expressions... etc |
    ADD_PRIOR,   // ADD or SUB                                                        |  FROM WEAKEST PRIORITY
    MUL_PRIOR,   // MUL                                                               | 
    POW_PRIOR,   // ^                                                                 |  TO STRONGEST PRIORITY
    UNARY_PRIOR, // sin, cos, tan...                                                  |
    LEAF_PRIOR,  // NUM or VAR                                                        V
};

struct OpInfo
{
    OpType op;
    const char* designation;
    const char* op_name;
    const char* tex_name;
    int arg_amount;

    OpPriority op_prior;

    CalcFunc    calc_func;
    DiffFunc    diff_func;
    TexDumpFunc tex_dump_func;
};

extern const OpInfo OP_TABLE[TOTAL_OPS];

#endif