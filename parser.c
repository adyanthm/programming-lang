#include "lexer.h"
#include <stdlib.h>
#include "parser.h"

void free_tokens(TokenArray *arr){
    free(arr->tokens);
    arr->tokens = NULL;
    arr->count = arr->capacity = 0;
}

int add_token(token tok, TokenArray *arr){
    /* returns 1 on success, 0 on failure. */

    if (arr->capacity < (arr->count + 1)) {
        int new_cap = arr->capacity * 2;

        token *tmp = realloc(arr->tokens, new_cap * sizeof(token));
        if (tmp == NULL) return 0;

        arr->tokens = tmp;
        arr->capacity = new_cap;
    }

    arr->tokens[arr->count++] = tok;

    return 1;
}

int tokenize(char *buf, TokenArray *out){
    /* returns 1 on success, 0 on failure. */

    // Initialize "out" array
    out->capacity = 8;
    out->count = 0;
    out->tokens = malloc(out->capacity * sizeof(token));
    if (out->tokens == NULL) return 0;

    // start adding tokens.
    int i = 0;
    for (;;){
        token tok = get_token(buf, &i);
        if (add_token(tok, out) == 0) {
            free_tokens(out); // frees before failure - no memory leaks :)
            return 0;
        }
        if (tok.type == TOK_EOF) break;
    }

    return 1;
}
