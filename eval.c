#include "parser.h"

int eval(const Node *n, int *out) {
    // NOTE: returns 1 on success, 0 on failure.
    // result is written to *out

    if (!n) return 0;

    if (n->type == NODE_NUMBER) {
        *out = n->val;
        return 1;
    }

    int left, right;
    if (!eval(n->left, &left) || !eval(n->right, &right))
        return 0;

    switch (n->op) { 
        case '+':   *out = left + right; return 1;
        case '-':   *out = left - right; return 1;
        case '*':   *out = left * right; return 1;
        case '/':
            if (right != 0) {
                *out = left / right;
                return 1;
            } else return 0; // division by zero.
        default:
            return 0;
    }
}
