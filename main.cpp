#include <stdlib.h>
#include "diff/report.h"


const char* TEX_FILENAME = "dump/tex_dump.tex";
const char* EXPR_FILENAME = "data/math_expr.txt";

int main(void)
{
    RunDifferentiatorAnalysis(EXPR_FILENAME, TEX_FILENAME);

    return EXIT_SUCCESS;
}