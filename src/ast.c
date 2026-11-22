/*
 * Abstract Syntax Tree functionality for Phobos programming language.
 */

#include <stdlib.h>
#include "ast.h"
#include "error.h"

char *astnode_type_string(AstNodeType type) {
    switch (type) {
        case ASTNODE_BINARY_EXPR: return "Binary Expression";
        case ASTNODE_BLOCK_STMT: return "Block Statement";
        case ASTNODE_FUNC_DECL: return "Function Declaration";
        case ASTNODE_FUNC_PARAM: return "Function Parameter";
        case ASTNODE_IDENTIFIER: return "Identifier";
        case ASTNODE_NUMERIC_LITERAL: return "Numeric Literal";
        case ASTNODE_PTR_TYPE: return "Pointer";
        case ASTNODE_SELECTOR_EXPR: return "Selector Expression";
        case ASTNODE_STRUCT_DECL: return "Struct Declaration";
        case ASTNODE_STRUCT_FIELD: return "Struct Field";
        case ASTNODE_VAR_DECL: return "Variable Declaration";

        default: return "UNKNOWN";
    }
}

uint32_t astnode_end(AstNode *node)
{
    switch (node->type)
    {
        case ASTNODE_BINARY_EXPR:
            return astnode_end(node->binary_expr.right);

        case ASTNODE_BLOCK_STMT:
            return node->block_stmt.rbrace->end;

        case ASTNODE_FUNC_DECL:
            return astnode_end(node->func_decl.statements);

        case ASTNODE_FUNC_PARAM:
            return astnode_end(node->func_param.type);

        case ASTNODE_IDENTIFIER:
            return node->token->end;

        case ASTNODE_NUMERIC_LITERAL:
            return node->token->end;

        case ASTNODE_PTR_TYPE:
            return astnode_end(node->ptr_type.base_type);

        case ASTNODE_SELECTOR_EXPR:
            return node->selector_expr.ident->end;

        case ASTNODE_STRUCT_DECL:
            return node->struct_decl.rbrace->end;

        case ASTNODE_STRUCT_FIELD:
            return astnode_end(node->struct_field.type);

        case ASTNODE_VAR_DECL:
            return node->var_decl.init_expr ? astnode_end(node->var_decl.init_expr) : astnode_end(node->var_decl.declared_type);
    }
}

uint32_t astnode_start(AstNode *node) {
    switch (node->type) {
        case ASTNODE_BINARY_EXPR:
            return astnode_start(node->binary_expr.left);

        case ASTNODE_BLOCK_STMT:
            return node->block_stmt.lbrace->start;

        case ASTNODE_FUNC_DECL:
            return node->func_decl.func_keyword->start;
        
        case ASTNODE_FUNC_PARAM:
            return node->func_param.name->start;

        case ASTNODE_PTR_TYPE:
            return node->ptr_type.ptr->start;

        case ASTNODE_SELECTOR_EXPR:
            return astnode_start(node->selector_expr.left);

        case ASTNODE_STRUCT_DECL:
            return node->struct_decl.struct_keyword->start;

        case ASTNODE_STRUCT_FIELD:
            return node->struct_field.name->start;

        case ASTNODE_VAR_DECL:
            return node->var_decl.var->start;

        default:
            return node->token->start;
    }
}

static AstNode *create_astnode(AstNodeType type) {
    AstNode *node = malloc(sizeof(AstNode));

    if (!node)
        fatal_error("Unable to create ast node.", EOUT_OF_MEMORY);

    node->type = type;
    node->next = NULL;
    return node;
}

extern AstNode *create_block_stmt_astnode(Token *lbrace, AstNode *statements, Token *rbrace)
{
    AstNode *node = create_astnode(ASTNODE_BLOCK_STMT);
    node->block_stmt.lbrace = lbrace;
    node->block_stmt.statements = statements;
    node->block_stmt.rbrace = rbrace;
    return node;
}

AstNode *create_const_decl_astnode(Token *const_keyword, AstNode *ident, AstNode *declared_type, AstNode *init_expr) {
    AstNode *node = create_astnode(ASTNODE_CONST_DECL);
    node->const_decl.const_keyword = const_keyword;
    node->const_decl.ident = ident;
    node->const_decl.declared_type = declared_type;
    node->const_decl.init_expr = init_expr;
    return node;
}

AstNode *create_error_astnode(ErrorCode error_code, Token *token)
{
    AstNode *node = create_astnode(ASTNODE_ERROR);
    node->error.code = error_code;
    node->error.token = token;
    return node;
}

AstNode *create_func_decl_astnode(Token *func_keyword, AstNode *name, AstNode *parameters, AstNode *return_type, AstNode *statements)
{
    AstNode *node = create_astnode(ASTNODE_FUNC_DECL);
    node->func_decl.func_keyword = func_keyword;
    node->func_decl.name = name;
    node->func_decl.parameters = parameters;
    node->func_decl.return_type = return_type;
    node->func_decl.statements = statements;
    return node;
}

AstNode *create_func_param_astnode(Token *name, AstNode *type)
{
    AstNode *node = create_astnode(ASTNODE_FUNC_PARAM);
    node->func_param.name = name;
    node->func_param.type = type;
    return node;
}

extern AstNode *create_struct_decl_astnode(Token *struct_keyword, Token *name, AstNode *fields, Token *rbrace)
{
    AstNode *node = create_astnode(ASTNODE_STRUCT_DECL);
    node->struct_decl.struct_keyword = struct_keyword;
    node->struct_decl.name = name;
    node->struct_decl.fields = fields;
    node->struct_decl.rbrace = rbrace;
    return node;
}

extern AstNode *create_struct_field_astnode(Token *name, AstNode *type)
{
    AstNode *node = create_astnode(ASTNODE_STRUCT_FIELD);
    node->struct_field.name = name;
    node->struct_field.type = type;
    return node;
}

extern AstNode *create_ptr_type_astnode(Token *ptr, AstNode *base_type)
{
    AstNode *node = create_astnode(ASTNODE_PTR_TYPE);
    node->ptr_type.ptr = ptr;
    node->ptr_type.base_type = base_type;
    return node;
}

extern AstNode *create_var_decl_astnode(Token *var, AstNode *ident, AstNode *declared_type, AstNode *init_expr)
{
    AstNode *node = create_astnode(ASTNODE_VAR_DECL);
    node->var_decl.var = var;
    node->var_decl.ident = ident;
    node->var_decl.declared_type = declared_type;
    node->var_decl.init_expr = init_expr;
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

// Statements

AstNode *create_defer_stmt_astnode()
{
    AstNode *node = create_astnode(ASTNODE_DEFER_STMT);
    return node;
}

AstNode *craete_block_stmt_astnode(Token *lbrace, AstNode *statements, Token *rbrace)
{
    AstNode *node = create_astnode(ASTNODE_BLOCK_STMT);
    node->block_stmt.lbrace = lbrace;
    node->block_stmt.statements = statements;
    node->block_stmt.rbrace = rbrace;
    return node;
}

/* AST printing helpers */

// Print a key + child AstNode (handles NULL cleanly!)
static void json_node(FILE *file, const char *key, AstNode *child) {
    fprintf(file, ", \"%s\": ", key);
    
    if (child)
        print_astnode(file, child);
    else 
        fprintf(file, "null");
}

// Print a key + Token
static void json_token(FILE *f, const char *key, Token *token)
{
    fprintf(f, ", \"%s\": ", key);

    if (token)
        print_token(f, token);
    else
        fprintf(f, "null");
}

// Print a linked list of AstNodes (assuming a `next` pointer on AstNode)
static void json_node_list(FILE *f, const char *key, AstNode *head)
{
    fprintf(f, ", \"%s\": [", key);

    for (AstNode *cur = head; cur; cur = cur->next)
    {
        if (cur != head)
            fprintf(f, ", ");

        print_astnode(f, cur);
    }

    fprintf(f, "]");
}

extern void print_astnode(FILE *file, AstNode *node)
{
    if (!node)
    {
        fprintf(file, "null");
        return;
    }

    fprintf(file, "{ \"node\": \"%s\", \"start\": %d, \"end\": %d", astnode_type_string(node->type), astnode_start(node), astnode_end(node));

    switch (node->type)
    {
        case ASTNODE_BINARY_EXPR:
            json_node(file, "left", node->binary_expr.left);
            json_token (file, "op", node->binary_expr.op);
            json_node(file, "right", node->binary_expr.right);
            break;

        case ASTNODE_BLOCK_STMT:
            json_token(file, "lbrace", node->block_stmt.lbrace);
            json_node_list(file, "statements", node->block_stmt.statements);
            json_token(file, "rbrace", node->block_stmt.rbrace);
            break;

        case ASTNODE_FUNC_DECL:
            fprintf(file, ", \"name\": ");
            print_astnode(file, node->func_decl.name);
            fprintf(file, ", \"params\": ");

            if (node->func_decl.parameters)
                print_astnode(file, node->func_decl.parameters);
            else
                fprintf(file, "<None>");

            fprintf(file, ", \"return_type\": ");

            if (node->func_decl.return_type)
                print_astnode(file, node->func_decl.return_type);
            else
                fprintf(file, "<None>");

            fprintf(file, ", \"statements\": ");

            if (node->func_decl.statements)
                print_astnode(file, node->func_decl.statements);
            else
                fprintf(file, "<None>");
            break;

        case ASTNODE_IDENTIFIER:
            fprintf(file, ", \"name\": \"%s\" ", interned_string_value(node->token->ident));
            break;

        case ASTNODE_NUMERIC_LITERAL:
            fprintf(file, ", \"value\": %ld ", node->token->integer_literal);
            break;

        case ASTNODE_PTR_TYPE:
            fprintf(file, ", \"base type\": ");
            print_astnode(file, node->ptr_type.base_type);
            break;

        case ASTNODE_SELECTOR_EXPR:
            fprintf(file, ", \"left\": ");
            print_astnode(file, node->selector_expr.left);
            fprintf(file, ", \"dot\": ");
            print_token(file, node->selector_expr.dot);
            fprintf(file, ", \"ident\": ");
            print_token(file, node->selector_expr.ident);
            break;
        
        case ASTNODE_STRUCT_DECL:
            fprintf(file, ", \"name\": ");
            print_token(file, node->struct_decl.name);
            fprintf(file, ", \"fields\": [");

            for (AstNode *field = node->struct_decl.fields; field; field = field->next)
            {
                if (field != node->struct_decl.fields)
                    fprintf(file, ", ");

                print_astnode(file, field);
            }

            fprintf(file, "]");
            break;

        case ASTNODE_STRUCT_FIELD:
            fprintf(file, ", \"name\": ");
            print_token(file, node->struct_field.name);
            fprintf(file, ", \"type\": ");
            print_astnode(file, node->struct_field.type);
            break;
            
        case ASTNODE_VAR_DECL:
            fprintf(file, ", \"ident\": ");
            print_astnode(file, node->var_decl.ident);

            if (node->var_decl.declared_type) {
                fprintf(file, ", \"declared_type\": ");
                print_astnode(file, node->var_decl.declared_type);
            }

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
