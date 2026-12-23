#include <stdio.h>
#include <stdlib.h>
#include "parser.h"
#include "eval.h"

#define MAX_FILE_SIZE (1024 * 8)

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

int main(int argc, char **argv){
    int c;

    if (argc != 2) {
        printf("Usage: main <filename>");
        return 1;
    }
    
    FILE *fptr;
    errno_t err = fopen_s(&fptr, argv[1], "r");
    if (err) {
        printf("Cannot open '%s'\n", argv[1]);
        return 1;
    }
    
    fseek(fptr, 0, SEEK_END);
    long size = ftell(fptr);
    fseek(fptr, 0, SEEK_SET);

    char *buf = malloc(size + 1);  // +1 for null terminator
    if (!buf) { printf("OOM\n"); fclose(fptr); return 1; }

    size_t n = fread(buf, 1, size, fptr);
    buf[n] = '\0';

    printf("Input: \n%s\n", buf);

    TokenArray arr;

    if (!tokenize(buf, &arr)) {
        printf("Tokenize failure\n"); 
        return 1; 
    }

    Node *parsed = parse(&arr);

    if (!parsed) {
        printf("Syntax error\n");
    } else {
        printf("AST Tree: \n");
        printf("%s", ast_to_str(parsed));
        printf("\n");
    }

    printf("\nEvaluated Output: ");
    int output;
    if (!eval(parsed, &output)) {
        printf("Evaluation failed");
        return 1;
    }
    printf("%d", output);

    free_tokens(&arr);
    free_ast(parsed);    
    free(buf);
    fclose(fptr);
}
