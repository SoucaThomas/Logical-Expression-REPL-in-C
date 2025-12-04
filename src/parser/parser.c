#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Forward declarations
static ASTNode* parse_expression(Parser* parser);
static ASTNode* parse_expression_1(Parser* parser, ASTNode* lhs, int min_precedence);
static ASTNode* parse_primary(Parser* parser);

static int get_precedence(TokenType type) {
    switch (type) {
        case TOKEN_AND:
            return 2;
        case TOKEN_OR:
            return 1;
        case TOKEN_IMPLIES:
            return 0;
        default:
            return -1;  // Not a binary operator
    }
}

static int is_binary_operator(TokenType type) { return type == TOKEN_AND || type == TOKEN_OR || type == TOKEN_IMPLIES; }

static int is_right_associative(TokenType type) { return type == TOKEN_IMPLIES; }

static void parser_advance(Parser* parser) {
    if (parser->current_token.type != TOKEN_EOF) {
        token_destroy(&parser->current_token);
        parser->current_token = lexer_next_token(parser->lexer);
    }
}

static Token* parser_peek(Parser* parser) { return &parser->current_token; }

static ASTNode* create_ast_node(Token token) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    if (!node) {
        fprintf(stderr, "Error: failed to allocate AST node\n");
        return NULL;
    }
    node->token = token;
    // Copy the token value string if it exists
    if (token.value) {
        size_t len = strlen(token.value) + 1;
        node->token.value = (char*)malloc(len);
        if (!node->token.value) {
            fprintf(stderr, "Error: failed to allocate token value\n");
            free(node);
            return NULL;
        }
        strcpy(node->token.value, token.value);
    } else {
        node->token.value = NULL;
    }
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    return node;
}

static ASTNode* parse_primary(Parser* parser) {
    Token* token = parser_peek(parser);

    // Check for EOF
    if (token->type == TOKEN_EOF) {
        fprintf(stderr, "Error: unexpected end of input\n");
        return NULL;
    }

    // Handle unary NOT operator
    if (token->type == TOKEN_NOT) {
        ASTNode* node = create_ast_node(*token);
        if (!node) return NULL;
        parser_advance(parser);  // advance after creating node (node has copied the value)

        node->right = parse_primary(parser);  // NOT is unary, so we use right child
        if (node->right) {
            node->right->parent = node;
        }
        return node;
    }

    // Handle parentheses
    if (token->type == TOKEN_L_PAR) {
        parser_advance(parser);  // consume '('
        ASTNode* expr = parse_expression(parser);

        if (parser_peek(parser)->type != TOKEN_R_PAR) {
            fprintf(stderr, "Error: expected ')'\n");
            if (expr) ast_node_destroy(expr);
            return NULL;
        }
        parser_advance(parser);  // consume ')'
        return expr;
    }

    // Handle identifiers
    if (token->type == TOKEN_IDENTIFIER) {
        ASTNode* node = create_ast_node(*token);
        parser_advance(parser);  // advance after creating node (node has copied the value)
        return node;
    }

    fprintf(stderr, "Error: unexpected token in primary expression\n");
    return NULL;
}

// Parse expression with precedence climbing (Pratt parser)
static ASTNode* parse_expression_1(Parser* parser, ASTNode* lhs, int min_precedence) {
    Token* lookahead = parser_peek(parser);

    while (is_binary_operator(lookahead->type) && get_precedence(lookahead->type) >= min_precedence) {
        // Create operator node before advancing (so we can copy the token value)
        ASTNode* op_node = create_ast_node(*lookahead);
        if (!op_node) {
            if (lhs) ast_node_destroy(lhs);
            return NULL;
        }
        TokenType op_type = lookahead->type;
        parser_advance(parser);

        ASTNode* rhs = parse_primary(parser);
        if (!rhs) {
            if (lhs) ast_node_destroy(lhs);
            if (op_node) ast_node_destroy(op_node);
            return NULL;
        }

        lookahead = parser_peek(parser);

        while (is_binary_operator(lookahead->type) &&
               (get_precedence(lookahead->type) > get_precedence(op_type) ||
                (is_right_associative(lookahead->type) && get_precedence(lookahead->type) == get_precedence(op_type)))) {
            int next_precedence = get_precedence(lookahead->type);
            int op_precedence = get_precedence(op_type);
            int new_min = op_precedence + (next_precedence > op_precedence ? 1 : 0);

            rhs = parse_expression_1(parser, rhs, new_min);
            if (!rhs) {
                if (lhs) ast_node_destroy(lhs);
                if (op_node) ast_node_destroy(op_node);
                return NULL;
            }

            lookahead = parser_peek(parser);
        }

        op_node->left = lhs;
        op_node->right = rhs;
        if (lhs) lhs->parent = op_node;
        if (rhs) rhs->parent = op_node;

        lhs = op_node;
    }

    return lhs;
}

// Entry point
static ASTNode* parse_expression(Parser* parser) {
    ASTNode* primary = parse_primary(parser);
    if (!primary) {
        return NULL;
    }
    return parse_expression_1(parser, primary, 0);
}

Parser* parser_create(Lexer* lexer) {
    Parser* parser = (Parser*)malloc(sizeof(Parser));
    if (!parser) {
        fprintf(stderr, "Error initializing parser\n");
        free(parser);
        return NULL;
    }
    parser->lexer = lexer;
    parser->current_token = lexer_next_token(lexer);
    return parser;
}

void parser_destroy(Parser* parser) {
    if (parser) {
        // Destroy the current token before destroying the lexer
        token_destroy(&parser->current_token);
        lexer_destroy(parser->lexer);
        free(parser);
    }
}

ASTTree* parser_parse(Parser* parser) {
    ASTTree* ast_tree = (ASTTree*)malloc(sizeof(ASTTree));
    if (!ast_tree) {
        fprintf(stderr, "Error: failed to allocate AST tree\n");
        return NULL;
    }

    ast_tree->root = parse_expression(parser);
    if (!ast_tree->root) {
        free(ast_tree);
        return NULL;
    }

    return ast_tree;
}

void ast_tree_destroy(ASTTree* ast_tree) {
    if (ast_tree) {
        ast_node_destroy(ast_tree->root);
        free(ast_tree);
    }
}
void ast_node_destroy(ASTNode* ast_node) {
    if (ast_node) {
        if (ast_node->left) {
            ast_node_destroy(ast_node->left);
        }
        if (ast_node->right) {
            ast_node_destroy(ast_node->right);
        }
        if (ast_node->token.value) {
            free(ast_node->token.value);
        }
        free(ast_node);
    }
}