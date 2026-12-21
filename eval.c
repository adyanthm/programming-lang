#include "parser.h"
#include <stdio.h>
#include <stdlib.h>

void eval(Node *ast_tree) {
    char *expr = ast_to_str(ast_tree);
    if (!expr) return;

    char command[1024];
    snprintf(command, sizeof command,
            "sbcl --noinform --eval \"(print %s)\" --quit", expr);
    free(expr);

    system(command);
}
