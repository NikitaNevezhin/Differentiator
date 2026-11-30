#include "op_tex.h"

#include "../utils/FloatTools.h"
#include "../diff/dsl.h"
#include "../diff/tex_dump.h"
#include "op_table.h"

static int   TexDumpSubtree      (FILE* tex_file, Node* node, OpPriority parent_prior, bool parens_on_equal);

static int TexDumpSubtree(FILE* tex_file, Node* node, OpPriority parent_prior, bool parens_on_equal)
{
    assert(tex_file);
    if (node == NULL) return 0;

    // negative num - WRITE PARENS, MAN!
    if (node->node_type == NUM && node->val.num_val < 0) 
    {
        fprintf(tex_file, "(%lg)", node->val.num_val);
        return 0;
    }
    // if it's not op and not negative, do basic dump
    else if (node->node_type != OP)
    {
        TexDumpNode(tex_file, node);
        return 0;
    }
    // hell yeah, lets go to the ops
    
    OpPriority child_prior = OP_TABLE[node->val.op_type].op_prior;

    bool is_parens_needed = false;
    // e.g. 2 * (2 + 3). child_prior (+) is less, hence need parens. Otherwise we will get 2 * 2 + 3
    // secondly, for a - (b - c) we also need parens. Otherwise we will get a - b - c
    // parens on equal is true whenever ops are equal and we are working with the right child for ops like sub or div

    is_parens_needed = (child_prior < parent_prior) || (child_prior == parent_prior && parens_on_equal);

    if (is_parens_needed) fprintf(tex_file, "\\left(");
    OP_TABLE[node->val.op_type].tex_dump_func(tex_file, node);
    if (is_parens_needed) fprintf(tex_file, "\\right)");

    return 0;
}

int TexDumpAdd(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    TexDumpSubtree(tex_file, node->left, ADD_PRIOR, false); // false for left associative op ADD
    fprintf(tex_file, " + ");
    TexDumpSubtree(tex_file, node->right, ADD_PRIOR, false); // false for right associative op ADD

    return 0;
}

int TexDumpSub(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    if (!_LEFT_0) TexDumpSubtree(tex_file, node->left, ADD_PRIOR, false); // false for left associative op SUB
    fprintf(tex_file, " - ");
    TexDumpSubtree(tex_file, node->right, ADD_PRIOR, true); // true for right NON-associative op SUB

    return 0;
}

int TexDumpMul(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    TexDumpSubtree(tex_file, node->left, MUL_PRIOR, false); // false for left associative op MUL
    fprintf(tex_file, " \\cdot ");
    TexDumpSubtree(tex_file, node->right, MUL_PRIOR, false); // false for right associative op MUL

    return 0;
}

int TexDumpDiv(FILE* tex_file, Node* node)
{
    assert(node);
    assert(tex_file);

    fprintf(tex_file, "\\frac{");
    TexDumpSubtree(tex_file, node->left, NO_PARENS_PRIOR, false); // no need for parens in numerator
    fprintf(tex_file, "}");
    fprintf(tex_file, "{");
    TexDumpSubtree(tex_file, node->right, NO_PARENS_PRIOR, false); // no need for parens in denumerator
    fprintf(tex_file, "}");

    return 0;
}

int TexDumpNroot(FILE* tex_file, Node* node) // is called inside TexDumpPow
{
    assert(tex_file);
    assert(node);
    
    int root_power = 1 / node->right->val.num_val;

    fprintf(tex_file, "\\sqrt[%d]", root_power);
    fprintf(tex_file, "{");
    TexDumpSubtree(tex_file, node->left, NO_PARENS_PRIOR, false);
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

    // work out case of (cos(x))^2 and alike
    if (node->left->node_type == OP && OP_TABLE[node->left->val.op_type].arg_amount == 1)
    {
        fprintf(tex_file, "%s^{", OP_TABLE[node->left->val.op_type].tex_name);
        TexDumpSubtree(tex_file, node->right, NO_PARENS_PRIOR, false);
        fprintf(tex_file, "}");

        fprintf(tex_file, "\\left(");
        TexDumpSubtree(tex_file, node->left->left, NO_PARENS_PRIOR, false);
        fprintf(tex_file, "\\right)");

        return 0;
    }

    TexDumpSubtree(tex_file, node->left, POW_PRIOR, true); // true for left NON-associative op POW
    fprintf(tex_file, "^");
    fprintf(tex_file, "{");
    TexDumpSubtree(tex_file, node->right, NO_PARENS_PRIOR, false); // no need in parens in exponent
    fprintf(tex_file, "}");

    return 0;
}

int TexDumpUnary(FILE* tex_file, Node* node)
{
    assert(tex_file);
    assert(node);

    fprintf(tex_file, "%s", OP_TABLE[node->val.op_type].tex_name);
    if (node->val.op_type != SQRT) fprintf(tex_file, "\\left(");
    else fprintf(tex_file, "{");
    TexDumpSubtree(tex_file, node->left, NO_PARENS_PRIOR, false); // false - unary op
    if (node->val.op_type != SQRT) fprintf(tex_file, "\\right)");
    else fprintf(tex_file, "}");

    return 0;
}