#include "diff/expr_parser.h"
#include "diff/tex_dump.h"
#include "diff/calc.h"
#include "diff/diff.h"
#include "diff/simplifier.h"

const char* TEX_FILENAME = "dump/tex_dump.tex";
const char* EXPR_FILENAME = "data/math_expr.txt";

int main(void)
{
    // double var_values[TOTAL_VARS] = {};
    // var_values[VAR_X] = 0;
    // var_values[VAR_Y] = 3;
    // var_values[VAR_Z] = 5;

    TexDumpStart(TEX_FILENAME);

    Tree test_tree = {};
    ParseTree(&test_tree, EXPR_FILENAME);

    TexDumpSection(
        TEX_FILENAME, "Given function", 
        "Let's take a look at the following expression:",
        "f(x)", &test_tree
    );

    Tree diff_tree = {};
    TreeInit(&diff_tree);

    diff_tree.root = Diff(test_tree.root, VAR_X);
    TexDumpSection(
        TEX_FILENAME, "Differentiating analysis", 
        "Obviously, the first derivative of the given expression:",
        "f'(x)", &diff_tree
    );

    SimplifyTree(&diff_tree);
    TexDumpSection(
        TEX_FILENAME, 
        "Simplifying", 
        "After basic arithmetic transformations, the derivative:",
        "f'(x)", &diff_tree
    );

    TexDumpPlot(
        TEX_FILENAME, 
        "Original function graph", "f(x)", "blue",
        &test_tree, -10, 10, 0.1
    );

    TexDumpPlot(
        TEX_FILENAME, 
        "Derivative graph", "f'(x)", "red",
        &diff_tree, -10, 10, 0.1
    );


    TexDumpFinish(TEX_FILENAME);

    TreeDestroy(&test_tree);
    TreeDestroy(&diff_tree);

    return EXIT_SUCCESS;
}