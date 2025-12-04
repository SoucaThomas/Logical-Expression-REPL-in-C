#ifndef LEXER_H
#define LEXER_H

// Token types for logical operators: -> | & ~ ( )
typedef enum {
    TOKEN_IDENTIFIER,  // p, q, r, etc.
    TOKEN_IMPLIES,     // ->
    TOKEN_OR,          // |
    TOKEN_AND,         // &
    TOKEN_NOT,         // ~ or !
    TOKEN_L_PAR,       // (
    TOKEN_R_PAR,       // )
    TOKEN_EOF,         // End of file
} TokenType;

typedef struct {
    TokenType type;
    char* value;  // Dynamically allocated string
    int pos;      // Position in source
} Token;

typedef struct {
    char* source;
    int current_position;
    int source_length;
} Lexer;

Lexer* lexer_create(const char* source);
Token lexer_next_token(Lexer* lexer);
void lexer_destroy(Lexer* lexer);
void token_destroy(Token* token);

#endif  // LEXER_H