#include "lexer.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char lexer_current_char(Lexer* lexer) {
    if (lexer->current_position >= lexer->source_length) {
        return '\0';
    }
    return lexer->source[lexer->current_position];
}

static void lexer_advance(Lexer* lexer) { lexer->current_position++; }

static void lexer_skip_whitespace(Lexer* lexer) {
    while (isspace(lexer_current_char(lexer))) {
        lexer_advance(lexer);
    }
}

static int lexer_current_pos(Lexer* lexer) { return lexer->current_position; }

static char lexer_peek_char(Lexer* lexer) {
    if (lexer->current_position + 1 >= lexer->source_length) {
        return '\0';
    }
    return lexer->source[lexer->current_position + 1];
}

static void lexer_create_token(Token* token, TokenType type, const char* value, int pos) {
    token->type = type;
    if (value) {
        token->value = strdup(value);
    } else {
        token->value = NULL;
    }
    token->pos = pos;
}

Lexer* lexer_create(const char* source) {
    Lexer* l = (Lexer*)malloc(sizeof(Lexer));
    if (!l) {
        fprintf(stderr, "Error initializing lexer\n");
        return NULL;
    }
    l->source = strdup(source);
    if (!l->source) {
        fprintf(stderr, "Error copying source\n");
        free(l);
        return NULL;
    }
    l->current_position = 0;
    l->source_length = strlen(source);
    return l;
}

Token lexer_next_token(Lexer* lexer) {
    Token token;

    // skip whitespace
    lexer_skip_whitespace(lexer);

    // check for '\0'
    if (lexer_current_char(lexer) == '\0') {
        lexer_create_token(&token, TOKEN_EOF, NULL, lexer_current_pos(lexer));
        return token;
    }

    // if alpha -> identifier (single character for now)
    if (isalpha(lexer_current_char(lexer))) {
        char identifier[2] = {lexer_current_char(lexer), '\0'};
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_IDENTIFIER, identifier, pos);
        lexer_advance(lexer);
        return token;
    }

    // if '->' operator
    if (lexer_current_char(lexer) == '-' && lexer_peek_char(lexer) == '>') {
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_IMPLIES, "->", pos);
        lexer_advance(lexer);  // skip '-'
        lexer_advance(lexer);  // skip '>'
        return token;
    }

    // if '|' operator
    if (lexer_current_char(lexer) == '|') {
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_OR, "|", pos);
        lexer_advance(lexer);
        return token;
    }

    // if '&' operator
    if (lexer_current_char(lexer) == '&') {
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_AND, "&", pos);
        lexer_advance(lexer);
        return token;
    }

    // if '~' operator
    if (lexer_current_char(lexer) == '~') {
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_NOT, "~", pos);
        lexer_advance(lexer);
        return token;
    }

    // if '!' operator (alternative NOT)
    if (lexer_current_char(lexer) == '!') {
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_NOT, "!", pos);
        lexer_advance(lexer);
        return token;
    }

    // if '(' operator
    if (lexer_current_char(lexer) == '(') {
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_L_PAR, "(", pos);
        lexer_advance(lexer);
        return token;
    }

    // if ')' operator
    if (lexer_current_char(lexer) == ')') {
        int pos = lexer_current_pos(lexer);
        lexer_create_token(&token, TOKEN_R_PAR, ")", pos);
        lexer_advance(lexer);
        return token;
    }

    // if error
    fprintf(stderr, "Error: unexpected character '%c' at position %d\n", lexer_current_char(lexer), lexer_current_pos(lexer));
    exit(1);
}

void lexer_destroy(Lexer* lexer) {
    if (lexer) {
        if (lexer->source) {
            free(lexer->source);
        }
        free(lexer);
    }
}

void token_destroy(Token* token) {
    if (token && token->value) {
        free(token->value);
        token->value = NULL;
    }
}