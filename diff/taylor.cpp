#include "taylor.h"
#include "diff.h"
#include "calc.h"
#include "dsl.h"

char* CreateLittleO(VarIdx diff_var, const double var_values[], int n)
{
    assert(var_values);

    char* little_o = (char*)calloc(20, sizeof(char));
    sprintf(little_o, " + o((%s - %lg)^%d)", VAR_TABLE[diff_var].name, var_values[diff_var], n);

    return little_o;
}

Node* BuildTaylorTerm(double deriv_val, VarIdx diff_var, const double var_values[],  int k, int k_fact)
{
    assert(var_values);

    Node* deriv_part = _DIV(_NUM(deriv_val), _NUM((double)k_fact));  // f'(x0) / k!
    Node* var_part = _POW(_SUB(_VAR(diff_var), _NUM(var_values[diff_var])), _NUM((double)k)); // (x - x0)^k
    Node* term = _MUL(deriv_part, var_part);

    return term;
}

Tree* BuildTaylorSeries(Node* root, VarIdx diff_var, const double var_values[], int n)
{
    assert(root);
    assert(var_values);

    Tree* taylor_tree = (Tree*)calloc(1, sizeof(Tree*));
    TreeInit(taylor_tree);

    Node* curr_deriv = CopySubtree(root);

    int curr_fact = 1;

    for (int k = 0; k < n + 1; k++)
    {   
        if (k > 0) curr_fact *= k;

        double deriv_val = CalcTree(curr_deriv, var_values);

        Node* curr_term = BuildTaylorTerm(deriv_val, diff_var, var_values, k, curr_fact);

        if (taylor_tree->root == NULL) taylor_tree->root = curr_term;

        else taylor_tree->root = _ADD(taylor_tree->root, curr_term);

        if (k < n) 
        {
            Node* new_deriv = Diff(curr_deriv, diff_var);
            NodeDestroy(curr_deriv);
            curr_deriv = new_deriv;
        }
    }

    NodeDestroy(curr_deriv);

    return taylor_tree;
}