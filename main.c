#include <stdio.h>
#include "parser.h"

void print_token(token t) {
    printf("%s", tok_names[t.type]);
    if (t.type == TOK_INT) printf("(%d)", t.integer);
    else if (t.type == TOK_UNKNOWN) printf("('%c')", t.op);
}

void print_tokens(const TokenArray *arr) {
    for (int k = 0; k < arr->count; k++) {
        print_token(arr->tokens[k]);
        printf(k + 1 < arr->count ? " " : "\n");
    }
}

int main(void){
    char input[256];
    printf(">>> ");
    fgets(input, 255, stdin);

    TokenArray arr;

    if (!tokenize(input, &arr)) {
        printf("Tokenize failure\n"); 
        return 1; 
    }

    print_tokens(&arr);

    printf("count = %d\ncapacity = %d\n", arr.count, arr.capacity);

    free_tokens(&arr);
}
