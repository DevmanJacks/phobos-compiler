#pragma once

#include <stdint.h>
#include "error.h"
#include "token.h"

typedef enum {
    ASTNODE_BINARY_EXPR,
    ASTNODE_BLOCK_STMT,
    ASTNODE_CONST_DECL,
    ASTNODE_DEFER_STMT,
    ASTNODE_ERROR,
    ASTNODE_FUNC_DECL,
    ASTNODE_FUNC_SIGNATURE,
    ASTNODE_FUNC_PARAM,
    ASTNODE_IDENTIFIER,
    ASTNODE_IF_STMT,
    ASTNODE_NUMERIC_LITERAL,
    ASTNODE_PTR_TYPE,
    ASTNODE_RETURN_STMT,
    ASTNODE_SELECTOR_EXPR,
    ASTNODE_STRUCT_DECL,
    ASTNODE_STRUCT_FIELD,
    ASTNODE_VAR_DECL
} AstNodeType;

typedef struct ast_node {
    AstNodeType type;
    uint32_t start;
    uint32_t end;

    union {
        struct {
            struct ast_node *left;
            Token *op;
            struct ast_node *right;
        } binary_expr;
        struct {
            Token *lbrace;
            struct ast_node *statements;
            Token *rbrace;
        } block_stmt;
        struct {
            Token *const_keyword;
            struct ast_node *ident;
            struct ast_node *declared_type;
            struct ast_node *init_expr;
        } const_decl;
        struct {
            Token *func_keyword;
            struct ast_node *signature;
            struct ast_node *statements;
        } func_decl;
        struct {
            Token *name;
            struct ast_node *type;
        } func_param;
        struct {
            struct ast_node *name;
            struct ast_node *parameters;
            struct ast_node *return_type;
        } func_signature;
        struct {
            Token *ptr;
            struct ast_node *base_type;
        } ptr_type;
        struct {
            struct ast_node *left;  // Can be a simple ASTNODE_IDENTIFIER or another ASTNODE_SELECTOR_EXPR
            Token *dot;
            Token *ident;
        } selector_expr;
        struct {
            Token *struct_keyword;
            Token *name;
            struct ast_node *fields;
            Token *rbrace;
        } struct_decl;
        struct
        {
            Token *name;
            struct ast_node *type;
        } struct_field;
        Token *token;
        struct {
            Token *var;
            struct ast_node *ident;
            struct ast_node *declared_type;
            struct ast_node *init_expr;
        } var_decl;
    };

    // Link to next node in list
    struct ast_node *next;
} AstNode;

// Public functions
extern uint32_t astnode_len(AstNode *node);
extern uint32_t astnode_start(AstNode *node);

extern AstNode *create_error_astnode(uint32_t start, uint32_t end);

// Expressions
extern AstNode *create_binary_expr_astnode(AstNode *left, Token *op, AstNode *right);
extern AstNode *create_identifier_astnode(Token *t);
extern AstNode *create_integer_literal_astnode(Token *t);
extern AstNode *create_selector_expr_astnode(AstNode *left, Token *dot, Token *ident);

// Declarations
extern AstNode *create_const_decl_astnode(Token *var, AstNode *ident, AstNode *declared_type, AstNode *init_expr);
extern AstNode *create_func_decl_astnode(Token *func_keyword, AstNode *signature, AstNode *statements);
extern AstNode *create_func_param_astnode(Token *name, AstNode *type);
extern AstNode *create_func_signature(AstNode *name, AstNode *params, AstNode *return_type);
extern AstNode *create_struct_decl_astnode(Token *struct_keyword, Token *name, AstNode *fields, Token *rbrace);
extern AstNode *create_struct_field_astnode(Token *name, AstNode *type);
extern AstNode *create_var_decl_astnode(Token *var, AstNode *ident, AstNode *declared_type, AstNode *init_expr);

// Statements
extern AstNode *create_block_stmt_astnode(Token *lbrace, AstNode *statements, Token *rbrace);
extern AstNode *create_defer_stmt_astnode();

// Types
extern AstNode *create_ptr_type_astnode(Token *ptr, AstNode *base_type);

extern void print_astnode(FILE *file, AstNode *node);
