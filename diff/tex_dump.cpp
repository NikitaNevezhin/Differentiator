#include "tex_dump.h"
#include "../common/op_table.h"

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

    fprintf(tex_file, "$");
    TexDumpNode(tex_file, tree->root);
    fprintf(tex_file, "$");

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

    fprintf(tex_file, "\\documentclass[a4paper, 12pt]{article}\n");
    fprintf(tex_file, "\\title{Differentiator Tex Dump}\n");
    fprintf(tex_file, "\\author{Created and distributed by Nevezhin Labs}\n");
    fprintf(tex_file, "\\usepackage{graphicx}\n\n");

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
                   const char* function, Tree* tree)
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
    fprintf(tex_file, "\\[");
    fprintf(tex_file, "%s = ", function);

    TexDumpNode(tex_file, tree->root);

    fprintf(tex_file, "\n\\]\n\n");

    fclose(tex_file);

    return 0;
}