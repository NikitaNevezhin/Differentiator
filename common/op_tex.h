#ifndef OP_TEX_H

#define OP_TEX_H

#include <stdio.h>
#include "../tree/tree.h"
#include "op_table.h"

// -----------------------------
//      TEX_DUMP FUNCTIONS
// -----------------------------

int          TexDumpAdd          (FILE* tex_file, Node* node);

int          TexDumpSub          (FILE* tex_file, Node* node);

int          TexDumpMul          (FILE* tex_file, Node* node);

int          TexDumpDiv          (FILE* tex_file, Node* node);

int          TexDumpNroot        (FILE* tex_file, Node* node);

int          TexDumpPow          (FILE* tex_file, Node* node);

int          TexDumpUnary        (FILE* tex_file, Node* node);

#endif