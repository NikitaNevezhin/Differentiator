#ifndef TAYLOR_H

#define TAYLOR_H

#include "../tree/tree.h"

Node*   BuildTaylorTerm        (double deriv_val, VarIdx diff_var, const double var_values[],  int k, int k_fact);

Tree*   BuildTaylorSeries      (Node* root, VarIdx diff_var, const double var_values[], int n);


#endif
