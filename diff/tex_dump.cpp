#include "tex_dump.h"
#include "../common/op_table.h"
#include "calc.h"

int TexDumpNode(FILE* tex_file, Node* node)
{
    assert(tex_file);

    if (node == NULL) return 0;

    switch (node->node_type)
    {
        case NUM:
        {   
            if (node->val.num_val < 0) fprintf(tex_file, "(%lg)", node->val.num_val);

            else fprintf(tex_file, "%lg", node->val.num_val);
            
            break;
        }

        case VAR:
        {
            fprintf(tex_file, "%s", VAR_TABLE[node->val.var_idx].name);
            break;
        }

        case OP:
        {
            OpType curr_op = node->val.op_type;

            OP_TABLE[curr_op].tex_dump_func(tex_file, node);
            
            break;
        }

        default: return 1;
    }

    return 0;
}

int TreeTexDump(Tree* tree, const char* tex_filename)
{
    assert(tree);
    assert(tex_filename);

    FILE* tex_file = fopen(tex_filename, "a");

    if (tex_file == NULL)
    {
        PRINT_RED("Failed to open file in %s\n", __func__);
        return 1;
    }

    fprintf(tex_file, "\\begin{dmath*}\n");
    fprintf(tex_file, "I WAS INSERTED!\n");
    TexDumpNode(tex_file, tree->root);
    fprintf(tex_file, "\\end{dmath*}\n");

    fprintf(tex_file, "\n\n");
    
    fclose(tex_file);

    return 0;
}

int TexDumpStart(const char* tex_filename)
{
    assert(tex_filename);

    FILE* tex_file = fopen(tex_filename, "w");

    if (tex_file == NULL)
    {
        PRINT_RED("Failed to open file in %s\n", __func__);
        return 1;
    }

    fprintf(
        tex_file,
        "\\documentclass[a4paper, 12pt]{article}\n"
        "\\usepackage{amsmath, amssymb}\n"
        "\\usepackage{pgfplots}\n"
        "\\usepackage{graphicx}\n\n"
        "\\usepackage{breqn}\n"
        "\\pgfplotsset{compat=1.18}\n"
    );

    fprintf(
        tex_file, 
        "\\title{Differentiator Tex Dump}\n"
        "\\author{Created and distributed by Nevezhin Labs}\n"
    );

    fprintf(tex_file, "\\begin{document}\n\n");
    fprintf(tex_file, "\\maketitle\n");

    fclose(tex_file);

    return 0;
}

int TexDumpFinish(const char* tex_filename)
{
    assert(tex_filename);

    FILE* tex_file = fopen(tex_filename, "a");

    if (tex_file == NULL)
    {
        PRINT_RED("Failed to open file in %s\n", __func__);
        return 1;
    }

    fprintf(tex_file, "\\end{document}\n");

    fclose(tex_file);

    system("pdflatex -interaction=nonstopmode -output-directory=dump dump/tex_dump.tex > nul");

    return 0;
}

int TexDumpSection(const char* tex_filename, const char* section_name, const char* comment,
                   const char* function, Tree* tree, const char* after_words)
{
    assert(tex_filename);
    assert(section_name);
    assert(comment);
    assert(function);
    assert(tree);

    FILE* tex_file = fopen(tex_filename, "a");

    if (tex_file == NULL)
    {
        PRINT_RED("Failed to open file in %s\n", __func__);
        return 1;
    }

    fprintf(tex_file, "\\section*{%s}\n", section_name);
    fprintf(tex_file, "%s\n", comment);
    fprintf(tex_file, "\\begin{dmath*}\n");
    fprintf(tex_file, "%s = ", function);

    TexDumpNode(tex_file, tree->root);
    fprintf(tex_file, after_words);
    
    fprintf(tex_file, "\n\\end{dmath*}\n\n");

    fclose(tex_file);

    return 0;
}

int TexDumpPlot(const char* tex_filename, const char* title, const char* function, const char* color,
                Tree* tree, double x_min, double x_max, double step)
{
    assert(tex_filename);
    assert(title);
    assert(function);
    assert(color);
    assert(tree);

    double var_values[TOTAL_VARS] = {};

    FILE* tex_file = fopen(tex_filename, "a");

    if (tex_file == NULL)
    {
        PRINT_RED("Failed to open file in %s\n", __func__);
        return 1;
    }

    fprintf(tex_file, "\\subsection*{%s}\n", title);
    fprintf(
        tex_file, 
        "\\begin{center}\n"
        "\\begin{tikzpicture}\n"
        "\\begin{axis}[\n"
        "    width=14cm, height=8cm,\n"
        "    axis lines = middle,\n"
        "    xlabel = {$x$}, ylabel = {$y$},\n"
        "    grid = major,\n"
        "    legend pos = north west\n"
        "]\n"
    );

    // drawing f(x)
    fprintf(tex_file, "\\addplot[color=%s, thick, smooth] coordinates {\n", color);

    var_values[VAR_X] = x_min;
    while (var_values[VAR_X] <= x_max)
    {
        double f = CalcTree(tree->root, var_values);
        
        if (isfinite(f) && fabs(f) < 100)
            fprintf(tex_file, "    (%.4f, %.4f)\n", var_values[VAR_X], f);

        else
            fprintf(tex_file, "    (%.4f, nan)\n", var_values[VAR_X]);

        var_values[VAR_X] += step;
    }

    fprintf(tex_file, "};\n\\addlegendentry{$%s$}\n", function);

    fprintf(
        tex_file, 
        "\\end{axis}\n"
        "\\end{tikzpicture}\n"
        "\\end{center}\n\n"
    );

    fclose(tex_file);

    return 0;
}

//TODO:FIX COPYPASTE!!!!

int TexDumpDoublePlot(const char* tex_filename, const char* title, const char* function, const char* color,
                      Tree* tree_1, Tree* tree_2, double x_min, double x_max, double step)
{
    assert(tex_filename);
    assert(title);
    assert(function);
    assert(color);
    assert(tree_1);
    assert(tree_2);

    double var_values[TOTAL_VARS] = {};

    FILE* tex_file = fopen(tex_filename, "a");

    if (tex_file == NULL)
    {
        PRINT_RED("Failed to open file in %s\n", __func__);
        return 1;
    }

    fprintf(tex_file, "\\subsection*{%s}\n", title);
    fprintf(
        tex_file, 
        "\\begin{center}\n"
        "\\begin{tikzpicture}\n"
        "\\begin{axis}[\n"
        "    width=14cm, height=8cm,\n"
        "    axis lines = middle,\n"
        "    xlabel = {$x$}, ylabel = {$y$},\n"
        "    grid = major,\n"
        "    legend pos = north west\n"
        "]\n"
    );

    // drawing f(x)
    fprintf(tex_file, "\\addplot[color=%s, thick, smooth] coordinates {\n", color);

    var_values[VAR_X] = x_min;
    while (var_values[VAR_X] <= x_max)
    {
        double f = CalcTree(tree_1->root, var_values);
        
        if (isfinite(f) && fabs(f) < 100)
            fprintf(tex_file, "    (%.4f, %.4f)\n", var_values[VAR_X], f);

        else
            fprintf(tex_file, "    (%.4f, nan)\n", var_values[VAR_X]);

        var_values[VAR_X] += step;
    }

    fprintf(tex_file, "};\n\\addlegendentry{$%s$}\n", function);

    fprintf(tex_file, "\\addplot[color=%s, thick, smooth] coordinates {\n", "orange"); //FIXME: color hardcode

    var_values[VAR_X] = x_min;
    while (var_values[VAR_X] <= x_max)
    {
        double f = CalcTree(tree_2->root, var_values);
        
        if (isfinite(f) && fabs(f) < 100)
            fprintf(tex_file, "    (%.4f, %.4f)\n", var_values[VAR_X], f);

        else
            fprintf(tex_file, "    (%.4f, nan)\n", var_values[VAR_X]);

        var_values[VAR_X] += step;
    }

    fprintf(tex_file, "};\n\\addlegendentry{$%s$}\n", "\\text{Taylor}");

    fprintf(
        tex_file, 
        "\\end{axis}\n"
        "\\end{tikzpicture}\n"
        "\\end{center}\n\n"
    );

    fclose(tex_file);

    return 0;
}