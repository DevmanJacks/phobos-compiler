/*
 * Abstract Syntax Tree functionality for Phobos programming language.
 */

#include <stdlib.h>
#include "ast.h"
#include "error.h"

char *astnode_type_string(AstNodeType type) {
    switch (type) {
        case ASTNODE_BINARY_EXPR: return "Binary Expr";
        case ASTNODE_IDENTIFIER: return "Identifier";
        case ASTNODE_NUMERIC_LITERAL: return "Numeric Literal";
        case ASTNODE_SELECTOR_EXPR: return "Selector Expr";
        case ASTNODE_VAR_DECL: return "Variable Declaration";

        default: return "UNKNOWN";
    }
}

int astnode_start(AstNode *node) {
    switch (node->type) {
        case ASTNODE_BINARY_EXPR:
            return 0;

        case ASTNODE_SELECTOR_EXPR:
            return astnode_start(node->selector_expr.left);

        case ASTNODE_VAR_DECL:
            return node->var_decl.var->start;

        default:
            return node->token->start;
    }
}

int astnode_len(AstNode *node) {
    switch (node->type) {
        case ASTNODE_BINARY_EXPR:        
            while (node->binary_expr.right->type == ASTNODE_BINARY_EXPR)
                node = node->binary_expr.right;

            return astnode_start(node->binary_expr.right) + astnode_len(node->binary_expr.right);

        case ASTNODE_SELECTOR_EXPR:
            return node->selector_expr.ident->start + node->selector_expr.ident->len;

        case ASTNODE_VAR_DECL:
            if (node->var_decl.init_expr)
                return astnode_start(node->var_decl.init_expr) - node->var_decl.var->start + astnode_len(node->var_decl.init_expr);

            return astnode_start(node->var_decl.ident) - node->var_decl.var->start + astnode_len(node->var_decl.ident);

        default:
            return node->token->len;
    }
}

static AstNode *create_astnode(AstNodeType type) {
    AstNode *node = malloc(sizeof(AstNode));

    if (!node) {
        perror("Unable to create ast node.");
        exit(EOUT_OF_MEMORY);
    }

    node->type = type;
    return node;
}

// Expressions

extern AstNode *create_binary_expr_astnode(AstNode *left, Token *op, AstNode *right) {
    AstNode *node = create_astnode(ASTNODE_BINARY_EXPR);
    node->binary_expr.left = left;
    node->binary_expr.op = op;
    node->binary_expr.right = right;
    return node;
}

extern AstNode *create_identifier_astnode(Token *t) {
    AstNode *node = create_astnode(ASTNODE_IDENTIFIER);
    node->token = t;
    return node;
}

extern AstNode *create_integer_literal_astnode(Token *t) {
    AstNode *node = create_astnode(ASTNODE_NUMERIC_LITERAL);
    node->token = t;
    return node;
}

extern AstNode *create_selector_expr_astnode(AstNode *left, Token *dot, Token *ident)
{
    AstNode *node = create_astnode(ASTNODE_SELECTOR_EXPR);
    node->selector_expr.left = left;
    node->selector_expr.dot = dot;
    node->selector_expr.ident = ident;
    return node;
}

// Declarations

AstNode *create_const_decl_astnode(Token *var, AstNode *ident, AstNode *declared_type, AstNode *init_expr) {
    AstNode *node = create_astnode(ASTNODE_VAR_DECL);
    node->const_decl.var = var;
    node->const_decl.ident = ident;
    node->const_decl.declared_type = declared_type;
    node->const_decl.init_expr = init_expr;
    return node;
}

AstNode *create_var_decl_astnode(Token *var, AstNode *ident, AstNode *declared_type, AstNode *init_expr) {
    AstNode *node = create_astnode(ASTNODE_VAR_DECL);
    node->var_decl.var = var;
    node->var_decl.ident = ident;
    node->var_decl.declared_type = declared_type;
    node->var_decl.init_expr = init_expr;
    return node;
}

void print_astnode(FILE *file, AstNode *node) {
    fprintf(file, "{ \"node\": \"%s\", \"start\": %d, \"len\": %d", astnode_type_string(node->type), astnode_start(node), astnode_len(node));

    switch (node->type) {
        case ASTNODE_BINARY_EXPR:
            fprintf(file, ", \"left\": ");
            print_astnode(file, node->binary_expr.left);
            fprintf(file, ", \"op\": ");
            print_token(file, node->binary_expr.op);
            fprintf(file, ", \"right\": ");
            print_astnode(file, node->binary_expr.right);
            break;

        case ASTNODE_IDENTIFIER:
            fprintf(file, ", \"name\": \"%s\" ", interned_string_value(node->token->ident));
            break;

        case ASTNODE_NUMERIC_LITERAL:
            fprintf(file, ", \"value\": %d ", node->token->integer_literal);
            break;

        case ASTNODE_SELECTOR_EXPR:
            fprintf(file, ", \"left\": ");
            print_astnode(file, node->selector_expr.left);
            fprintf(file, ", \"dot\": ");
            print_token(file, node->selector_expr.dot);
            fprintf(file, ", \"ident\": ");
            print_token(file, node->selector_expr.ident);
            break;

        case ASTNODE_VAR_DECL:
            fprintf(file, ", \"ident\": ");
            print_astnode(file, node->var_decl.ident);

            if (node->var_decl.init_expr) {
                fprintf(file, ", \"init_expr\": ");
                print_astnode(file, node->var_decl.init_expr);
            }

            break;

        default:
            fprintf(file, "UNKNOWN (%d)", node->type);
            break;
    }

    fprintf(file, "}");
}
