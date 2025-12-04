#ifndef PARSER_H
#define PARSER_H

#include "../lexer/lexer.h"
typedef struct {
    Lexer* lexer;
    Token current_token;
} Parser;

typedef struct ASTNode {
    Token token;
    struct ASTNode* left;
    struct ASTNode* right;
    struct ASTNode* parent;
} ASTNode;

typedef struct ASTTree {
    ASTNode* root;
} ASTTree;

Parser* parser_create(Lexer* lexer);
void parser_destroy(Parser* parser);
ASTTree* parser_parse(Parser* parser);

void ast_tree_destroy(ASTTree* ast_tree);
void ast_node_destroy(ASTNode* ast_node);

#endif  // PARSER_H
