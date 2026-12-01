typedef enum  {
    TOK_INT,
    TOK_PLUS,
    TOK_MINUS,
    TOK_MULTIPLY,
    TOK_DIVIDE,
    TOK_EOF,
    TOK_UNKNOWN,
} tok_type;

typedef struct {
    tok_type tok_type;
    union {
        int integer;
        char op;
    };
} token;

typedef struct {
    int is_some;
    int val;
} OptionInt;

token get_token(char buf[], int *i);
