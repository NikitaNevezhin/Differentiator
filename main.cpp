#include <stdlib.h>
#include "utils/PrintColor.h"
#include "utils/StringTools.h"
#include "diff/report.h"


const char*   TEX_FILENAME = "dump/tex_dump.tex";
const char*  EXPR_FILENAME = "data/math_expr.txt";
const double    DEFAULT_X0 = 0;

int main(int argc, char* argv[])
{
    double taylor_x0 = 0;

    if (argc > 2)
    {
        PRINT_RED("Invalid command: expected one argument: coordinate for Taylor approximation\n");
        return EXIT_FAILURE;
    }

    else if (argc == 1)
    {
        taylor_x0 = DEFAULT_X0;
    }

    else
    {
        char* arg = argv[1];

        if (!IsStrDouble(arg))
        {
            PRINT_RED("Expected number as arg, got %s\n", arg);
            return EXIT_FAILURE;
        }

        taylor_x0 = strtod(arg, NULL);
    }

    RunDifferentiatorAnalysis(EXPR_FILENAME, TEX_FILENAME, taylor_x0);

    return EXIT_SUCCESS;
}