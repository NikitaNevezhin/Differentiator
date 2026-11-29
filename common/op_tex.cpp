#include "op_tex.h"

#include "../utils/FloatTools.h"
#include "../diff/dsl.h"
#include "../diff/tex_dump.h"
#include "op_table.h"

int TexDumpAdd(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    fprintf(tex_file, "\\left(");
    TexDumpNode(tex_file, node->left);
    fprintf(tex_file, " + ");
    TexDumpNode(tex_file, node->right);
    fprintf(tex_file, "\\right)");

    return 0;
}

int TexDumpSub(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    fprintf(tex_file, "\\left(");
    if (!_LEFT_0) TexDumpNode(tex_file, node->left);
    fprintf(tex_file, " - ");
    TexDumpNode(tex_file, node->right);
    fprintf(tex_file, "\\right)");

    return 0;
}

int TexDumpMul(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    fprintf(tex_file, "\\left(");
    TexDumpNode(tex_file, node->left);
    fprintf(tex_file, " \\cdot ");
    TexDumpNode(tex_file, node->right);
    fprintf(tex_file, "\\right)");

    return 0;
}

int TexDumpDiv(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    fprintf(tex_file, "\\left(");
    fprintf(tex_file, "\\frac{");
    TexDumpNode(tex_file, node->left);
    fprintf(tex_file, "}");
    fprintf(tex_file, "{");
    TexDumpNode(tex_file, node->right);
    fprintf(tex_file, "}");
    fprintf(tex_file, "\\right)");

    return 0;
}

int TexDumpNroot(FILE* tex_file, Node* node) // is called inside TexDumpPow
{
    assert(tex_file);
    assert(node);
    
    int root_power = 1 / node->right->val.num_val;

    fprintf(tex_file, "\\sqrt[%d]", root_power);
    fprintf(tex_file, "{");
    TexDumpNode(tex_file, node->left);
    fprintf(tex_file, "}");

    return 0;
}

int TexDumpPow(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    if (node->right->node_type == NUM && IsNatural(1 / node->right->val.num_val))
    {
        TexDumpNroot(tex_file, node);
        return 0;
    }

    fprintf(tex_file, "\\left(");
    TexDumpNode(tex_file, node->left);
    fprintf(tex_file, "\\right)");
    fprintf(tex_file, "^");
    fprintf(tex_file, "{");
    TexDumpNode(tex_file, node->right);
    fprintf(tex_file, "}");

    return 0;
}

int TexDumpUnary(FILE* tex_file, Node* node)
{
    assert(tex_file);
    assert(node);

    fprintf(tex_file, "%s\\left(", OP_TABLE[node->val.op_type].tex_name);
    TexDumpNode(tex_file, node->left);
    fprintf(tex_file, "\\right)");

    return 0;
}