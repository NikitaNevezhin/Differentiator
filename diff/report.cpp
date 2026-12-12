#include "report.h"

#include <assert.h>
#include "expr_parser.h"
#include "simplifier.h"
#include "tex_dump.h"
#include "taylor.h"


int RunDifferentiatorAnalysis(const char* expr_filename, const char* tex_filename, double taylor_x0)
{
    assert(expr_filename);
    assert(tex_filename);

    double x_min = taylor_x0 - 3;
    double x_max = taylor_x0 + 3;

    TexDumpStart(tex_filename);

    Tree test_tree = {};
    ParseTree(&test_tree, expr_filename);

    TexDumpSection(
        tex_filename, "Given function", 
        "Let's take a look at the following expression:",
        "f(x)", &test_tree, ""
    );

    // ------------ TAYLOR TESTING ---------------

    double var_values[3] = {};
    var_values[VAR_X] = taylor_x0;

    Tree* taylor_tree = BuildTaylorSeries(test_tree.root, VAR_X, var_values, 5);
    SimplifyTree(taylor_tree);

    char* little_o = CreateLittleO(VAR_X, var_values, 5);

    TexDumpSection(
        tex_filename, "Taylor Series analysis", 
        "One can easily verify that",
        "f(x)", taylor_tree, little_o
    );

    // -------------------------------------------

    Tree diff_tree = {};
    TreeInit(&diff_tree);

    diff_tree.root = Diff(test_tree.root, VAR_X);
    TexDumpSection(
        tex_filename, "Differentiating analysis", 
        "Obviously, the first derivative of the given expression:",
        "f'(x)", &diff_tree, ""
    );

    SimplifyTree(&diff_tree);
    TexDumpSection(
        tex_filename, 
        "Simplifying", 
        "After basic arithmetic transformations, the derivative:",
        "f'(x)", &diff_tree, ""
    );

    TexDumpPlot(
        tex_filename, 
        "Original function graph", "f(x)", "blue",
        &test_tree, x_min, x_max, 0.1
    );

    TexDumpPlot(
        tex_filename, 
        "Derivative graph", "f'(x)", "red",
        &diff_tree, x_min, x_max, 0.1
    );

    TexDumpDoublePlot(
        tex_filename,
        "Taylor Series graph", "f(x)", "blue",
        &test_tree, taylor_tree, x_min, x_max, 0.1
    );


    TexDumpFinish(tex_filename);

    TreeDestroy(&test_tree);
    TreeDestroy(&diff_tree);
    TreeDestroy(taylor_tree);
    free(taylor_tree);
    free(little_o);

    return 0;
}
