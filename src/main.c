#include "lexer/lexer.h"
#include <stdio.h>

const char *token_type_to_string(TokenType type) {
    switch (type) {
        case TOKEN_IDENTIFIER:
            return "IDENTIFIER";
        case TOKEN_IMPLIES:
            return "IMPLIES";
        case TOKEN_OR:
            return "OR";
        case TOKEN_AND:
            return "AND";
        case TOKEN_NOT:
            return "NOT";
        case TOKEN_L_PAR:
            return "L_PAR";
        case TOKEN_R_PAR:
            return "R_PAR";
        case TOKEN_EOF:
            return "EOF";
        default:
            return "UNKNOWN";
    }
}

void test_lexer(const char *input) {
    printf("\n=== Testing: \"%s\" ===\n", input);

    Lexer *lexer = lexer_create(input);
    if (!lexer) {
        printf("Failed to create lexer\n");
        return;
    }

    Token token;
    do {
        token = lexer_next_token(lexer);
        printf("Token: %-12s | Value: %-4s | Pos: %d\n", token_type_to_string(token.type), token.value ? token.value : "NULL",
               token.pos);
        token_destroy(&token);
    } while (token.type != TOKEN_EOF);

    lexer_destroy(lexer);
}

int main() {
    printf("Logical Expression Lexer Test\n");
    printf("==============================\n");

    // Test basic implication
    test_lexer("p->q");

    // Test implication with spaces
    test_lexer("p -> q");

    // Test complex expression
    test_lexer("(p->q)&(q->r)");

    // Test with all operators
    test_lexer("~p | q & r -> s");

    // Test nested parentheses
    test_lexer("((p->q)->(r->s))");

    // Test alternative NOT operator
    test_lexer("!p -> q");

    return 0;
}