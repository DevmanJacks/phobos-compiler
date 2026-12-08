#pragma once

#include <stdint.h>
#include "error.h"
#include "token.h"

typedef enum {
    ASTNODE_ARRAY_TYPE,
    ASTNODE_BINARY_EXPR,
    ASTNODE_BLOCK_STMT,
    ASTNODE_CONST_DECL,
    ASTNODE_DEFER_STMT,
    ASTNODE_ENUM_DECL,
    ASTNODE_ENUM_ITEM,
    ASTNODE_ERROR,
    ASTNODE_FUNC_CALL,
    ASTNODE_FUNC_DECL,
    ASTNODE_FUNC_SIGNATURE,
    ASTNODE_FUNC_PARAM,
    ASTNODE_IDENTIFIER,
    ASTNODE_IF_STMT,
    ASTNODE_INTERFACE_DECL,
    ASTNODE_NUMERIC_LITERAL,
    ASTNODE_PTR_TYPE,
    ASTNODE_RETURN_STMT,
    ASTNODE_SELECTOR_EXPR,
    ASTNODE_STRUCT_DECL,
    ASTNODE_STRUCT_FIELD,
    ASTNODE_TUPLE_TYPE,
    ASTNODE_TUPLE_ELEMENT,
    ASTNODE_VAR_DECL
} AstNodeType;

typedef struct ast_node {
    AstNodeType type;
    uint32_t start;
    uint32_t end;

    union {
        struct {
            struct ast_node *length_expr;
            struct ast_node *base_type;
        } array_type;
        struct {
            struct ast_node *left;
            Token *op;
            struct ast_node *right;
        } binary_expr;
        struct {
            struct ast_node *statements;
        } block_stmt;
        struct {
            struct ast_node *ident;
            struct ast_node *declared_type;
            struct ast_node *init_expr;
        } const_decl;
        struct {
            struct ast_node *name;
            struct ast_node *expr;
        } enum_item;
        struct {
            Token *name;
            struct ast_node *enum_items;
        } enum_decl;
        struct {
            struct ast_node *name;
            struct ast_node *args;
        } func_call;
        struct {
            struct ast_node *signature;
            struct ast_node *statements;
        } func_decl;
        struct {
            struct ast_node *name;
            struct ast_node *type;
        } func_param;
        struct {
            struct ast_node *name;
            struct ast_node *parameters;
            struct ast_node *return_type;
        } func_signature;
        InternedString identifier;
        int64_t integer_literal;
        struct {
            Token *name;
            struct ast_node *function_signatures;
        } interface_decl;
        struct {
            Token *ptr;
            struct ast_node *base_type;
        } ptr_type;
        struct {
            struct ast_node *expr;
        } return_stmt;
        struct {
            struct ast_node *left;
            struct ast_node *right;
        } selector_expr;
        struct {
            Token *name;
            struct ast_node *fields;
        } struct_decl;
        struct
        {
            Token *name;
            struct ast_node *type;
        } struct_field;
        struct {
            struct ast_node *identifier;
            struct ast_node *type;
        } tuple_element;
        struct {
            struct ast_node *tuple_elements;
        } tuple_type;
        struct {
            struct ast_node *ident;
            struct ast_node *declared_type;
            struct ast_node *init_expr;
        } var_decl;
    };

    // Link to next node in list
    struct ast_node *next;
} AstNode;

// Public functions
extern AstNode *create_array_type_astnode(uint32_t start, uint32_t end, AstNode *length_expr, AstNode *base_type);
extern AstNode *create_binary_expr_astnode(AstNode *left, Token *op, AstNode *right);
extern AstNode *create_error_astnode(uint32_t start, uint32_t end);
extern AstNode *create_func_call_astnode(uint32_t start, uint32_t end, AstNode *func_name, AstNode *args);
extern AstNode *create_identifier_astnode(Token *t);
extern AstNode *create_integer_literal_astnode(Token *t);
extern AstNode *create_selector_expr_astnode(uint32_t start, uint32_t end, AstNode *left, AstNode *right);

// Declarations
extern AstNode *create_const_decl_astnode(uint32_t start, uint32_t end, AstNode *ident, AstNode *declared_type, AstNode *init_expr);
extern AstNode *create_enum_decl_astnode(uint32_t start, uint32_t end, Token *name, AstNode *enum_items);
extern AstNode *create_enum_item_astnode(uint32_t start, uint32_t end, AstNode *name, AstNode *expr);
extern AstNode *create_func_decl_astnode(uint32_t start, uint32_t end, AstNode *signature, AstNode *statements);
extern AstNode *create_func_param_astnode(uint32_t start, uint32_t end, AstNode *name, AstNode *type);
extern AstNode *create_func_signature(uint32_t start, uint32_t end, AstNode *name, AstNode *params, AstNode *return_type);
extern AstNode *create_interface_decl_astnode(uint32_t start, uint32_t end, Token *name, AstNode *func_signatures);
extern AstNode *create_struct_decl_astnode(uint32_t start, uint32_t end, Token *name, AstNode *fields);
extern AstNode *create_struct_field_astnode(uint32_t start, uint32_t end, Token *name, AstNode *type);
extern AstNode *create_tuple_element_astnode(uint32_t start, uint32_t end, AstNode *ident, AstNode *type);
extern AstNode *create_tuple_type_astnode(uint32_t start, uint32_t end, AstNode *tuple_elements);
extern AstNode *create_var_decl_astnode(uint32_t start, uint32_t end, AstNode *ident, AstNode *declared_type, AstNode *init_expr);

// Statements
extern AstNode *create_block_stmt_astnode(uint32_t start, uint32_t end, AstNode *statements);
extern AstNode *create_defer_stmt_astnode();
extern AstNode *create_return_stmt(uint32_t start, uint32_t end, AstNode *expr);

// Types
extern AstNode *create_ptr_type_astnode(uint32_t start, uint32_t end, AstNode *base_type);

extern void print_astnode(FILE *file, AstNode *node);
