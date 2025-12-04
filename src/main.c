#include "lexer/lexer.h"
#include "parser/parser.h"
#include <stdio.h>

const char* token_type_to_string(TokenType type) {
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

void test_lexer(const char* input) {
    printf("\n=== Testing: \"%s\" ===\n", input);

    Lexer* lexer = lexer_create(input);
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

// Print AST node recursively with indentation
void print_ast_node(ASTNode* node, int depth) {
    if (!node) {
        return;
    }

    // Print indentation
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }

    // Print node information
    printf("Node: %s", token_type_to_string(node->token.type));
    if (node->token.value) {
        printf(" (value: %s)", node->token.value);
    }
    printf("\n");

    // Print children
    if (node->left) {
        print_ast_node(node->left, depth + 1);
    }
    if (node->right) {
        print_ast_node(node->right, depth + 1);
    }
}

// Print AST tree
void print_ast_tree(ASTTree* tree) {
    if (!tree || !tree->root) {
        printf("Empty AST tree\n");
        return;
    }

    printf("\nAST Tree:\n");
    printf("==========\n");
    print_ast_node(tree->root, 0);
}

void test_parser(const char* source_text) {
    printf("\n=== Parsing: \"%s\" ===\n", source_text);
    fflush(stdout);

    // Create lexer
    Lexer* lexer = lexer_create(source_text);
    if (!lexer) {
        printf("Failed to create lexer\n");
        return;
    }
    printf("Lexer created\n");
    fflush(stdout);

    // Create parser
    Parser* parser = parser_create(lexer);
    if (!parser) {
        printf("Failed to create parser\n");
        lexer_destroy(lexer);
        return;
    }
    printf("Parser created\n");
    fflush(stdout);

    // Parse expression
    ASTTree* tree = parser_parse(parser);
    if (!tree) {
        printf("Failed to parse expression\n");
        parser_destroy(parser);
        return;
    }
    printf("Expression parsed\n");
    fflush(stdout);

    // Print AST tree
    print_ast_tree(tree);
    fflush(stdout);

    // Cleanup
    ast_tree_destroy(tree);
    printf("Tree destroyed\n");
    fflush(stdout);
    parser_destroy(parser);
    printf("Parser destroyed\n");
    fflush(stdout);
}

int main() {
    printf("Logical Expression Parser Test\n");
    printf("==============================\n");

    // Test parsing expressions
    test_parser("p");
    test_parser("p->q");
    test_parser("(p & q) -> a");

    return 0;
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