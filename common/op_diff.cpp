#include "op_diff.h"

#include "../diff/diff.h"
#include "../diff/dsl.h"

Node* DiffAdd(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _ADD(_DL, _DR);
}

Node* DiffSub(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _SUB(_DL, _DR);
}

Node* DiffMul(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
}

Node* DiffDiv(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR));
}

Node* DiffPow(const Node* node, VarIdx diff_var)
{
    assert(node);

    bool base_contains_var = ContainsDiffVar(node->left, diff_var);
    bool exponent_contains_var = ContainsDiffVar(node->right, diff_var);

    if (!base_contains_var && !exponent_contains_var) // it is a num like 2^2
    {
        return _NUM(0); 
    }

    else if (!base_contains_var && exponent_contains_var) // it is smth like 2^x
    {
        return _MUL(_DL, _MUL(_LN(node->left), _CR));
    }

    else if (base_contains_var && !exponent_contains_var) // e.g. x^3
    {
        return _MUL(_DL, _MUL(_CR, _POW(_CL, _SUB(_CR, _NUM(1)))));
    }

    else
    {   
        return _MUL(_POW(_CL, _CR), _ADD(_MUL(_DR, _LN(_CL)), _MUL(_CR, _MUL(_DL, _DIV(_NUM(1), _CL)))));
    }
}

Node* DiffSin(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_COS(_CL), _DL);  // (sin(f))' = cos(f) * f'
}

Node* DiffCos(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _NEG(_MUL(_SIN(_CL), _DL));  // (cos(f))' = -sin(f) * f'
}


Node* DiffTan(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _DIV(_NUM(1), _POW(_COS(_CL), _NUM(2)))); // (tan(f))' = 1/(cos(f)^2) * f'
}

Node* DiffCot(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _NEG(_MUL(_DL, _DIV(_NUM(1), _POW(_SIN(_CL), _NUM(2))))); // (cot(f))' = -1 / (sin(f)^2) * f'
}

Node* DiffLn(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _DIV(_NUM(1), _CL)); // (ln(f))' = (1 / f) * f'
}

Node* DiffArcsin(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _DIV(_NUM(1), _SQRT(_SUB(_NUM(1), _POW(_CL, _NUM(2)))))); // (arcsin(f))' = 1/sqrt(1 - f^2) * f'
}

Node* DiffArccos(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _NEG(DiffArcsin(node, diff_var)); // (arccos(f))' = -(arcsin(f))'
}

Node* DiffArctan(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _DIV(_NUM(1), _ADD(_NUM(1), _POW(_CL, _NUM(2))))); // (arctan(f))' = 1 / (1 + f^2) * f'
}

Node* DiffSinh(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _COSH(_CL)); // (sinh(f))' = cosh(f) * f'
}

Node* DiffCosh(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _SINH(_CL)); // (cosh(f))' = sinh(f) * f'
}

Node* DiffTanh(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _DIV(_NUM(1), _POW(_COSH(_CL), _NUM(2)))); // (tanh(f))' = 1 / ((cosh(f)) ^ 2) * f'
}

Node* DiffExp(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, CopySubtree(node));
}

Node* DiffSqrt(const Node* node, VarIdx diff_var)
{
    assert(node);
    return _MUL(_DL, _DIV(_NUM(1), _MUL(_NUM(2), CopySubtree(node))));
}