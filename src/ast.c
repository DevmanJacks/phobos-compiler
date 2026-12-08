/*
 * Abstract Syntax Tree functionality for Phobos programming language.
 */

#include <stdlib.h>
#include "ast.h"
#include "error.h"

char *astnode_type_string(AstNodeType type) {
    switch (type) {
        case ASTNODE_ARRAY_TYPE: return "Array";
        case ASTNODE_BINARY_EXPR: return "Binary Expression";
        case ASTNODE_BLOCK_STMT: return "Block Statement";
        case ASTNODE_ENUM_DECL: return "Enum Declaration";
        case ASTNODE_ENUM_ITEM: return "Enum Item";
        case ASTNODE_FUNC_CALL: return "Function Call";
        case ASTNODE_FUNC_DECL: return "Function Declaration";
        case ASTNODE_FUNC_PARAM: return "Function Parameter";
        case ASTNODE_FUNC_SIGNATURE: return "Function Signature";
        case ASTNODE_IDENTIFIER: return "Identifier";
        case ASTNODE_INTERFACE_DECL: return "Interface Declaration";
        case ASTNODE_NUMERIC_LITERAL: return "Numeric Literal";
        case ASTNODE_PTR_TYPE: return "Pointer";
        case ASTNODE_RETURN_STMT: return "Return Statement";
        case ASTNODE_SELECTOR_EXPR: return "Selector Expression";
        case ASTNODE_STRUCT_DECL: return "Struct Declaration";
        case ASTNODE_STRUCT_FIELD: return "Struct Field";
        case ASTNODE_TUPLE_ELEMENT: return "Tuple Element";
        case ASTNODE_TUPLE_TYPE: return "Tuple";
        case ASTNODE_VAR_DECL: return "Variable Declaration";

        default: return "UNKNOWN";
    }
}

static AstNode *create_astnode(AstNodeType type, uint32_t start, uint32_t end)
{
    AstNode *node = malloc(sizeof(AstNode));

    if (!node)
        fatal_error("Unable to create ast node.", EOUT_OF_MEMORY);

    node->type = type;
    node->start = start;
    node->end = end;
    node->next = NULL;
    return node;
}

extern AstNode *create_array_type_astnode(uint32_t start, uint32_t end, AstNode *length_expr, AstNode *base_type)
{
    AstNode *node = create_astnode(ASTNODE_ARRAY_TYPE, start, end);
    node->array_type.length_expr = length_expr;
    node->array_type.base_type = base_type;
    return node;
}

extern AstNode *create_block_stmt_astnode(uint32_t start, uint32_t end, AstNode *statements)
{
    AstNode *node = create_astnode(ASTNODE_BLOCK_STMT, start, end);
    node->block_stmt.statements = statements;
    return node;
}

AstNode *create_const_decl_astnode(uint32_t start, uint32_t end, AstNode *ident, AstNode *declared_type, AstNode *init_expr) {
    AstNode *node = create_astnode(ASTNODE_CONST_DECL, start, end);
    node->const_decl.ident = ident;
    node->const_decl.declared_type = declared_type;
    node->const_decl.init_expr = init_expr;
    return node;
}

extern AstNode *create_enum_decl_astnode(uint32_t start, uint32_t end, Token *name, AstNode *enum_items)
{
    AstNode *node = create_astnode(ASTNODE_ENUM_DECL, start, end);
    node->enum_decl.name = name;
    node->enum_decl.enum_items = enum_items;
    return node;
}

extern AstNode *create_enum_item_astnode(uint32_t start, uint32_t end, AstNode *name, AstNode *expr)
{
    AstNode *node = create_astnode(ASTNODE_ENUM_ITEM, start, end);
    node->enum_item.name = name;
    node->enum_item.expr = expr;
    return node;
}

extern AstNode *create_error_astnode(uint32_t start, uint32_t end)
{
    AstNode *node = create_astnode(ASTNODE_ERROR, 0, 0);
    node->start= start;
    node->end = end;
    return node;
}

AstNode *create_func_decl_astnode(uint32_t start, uint32_t end, AstNode *signature, AstNode *statements)
{
    AstNode *node = create_astnode(ASTNODE_FUNC_DECL, start, end);
    node->func_decl.signature = signature;
    node->func_decl.statements = statements;
    return node;
}

AstNode *create_func_param_astnode(uint32_t start, uint32_t end, AstNode *name, AstNode *type)
{
    AstNode *node = create_astnode(ASTNODE_FUNC_PARAM, start, end);
    node->func_param.name = name;
    node->func_param.type = type;
    return node;
}

extern AstNode *create_func_signature(uint32_t start, uint32_t end, AstNode *name, AstNode *params, AstNode *return_type)
{
    AstNode *node = create_astnode(ASTNODE_FUNC_SIGNATURE, start, end);
    node->func_signature.name = name;
    node->func_signature.parameters = params;
    node->func_signature.return_type = return_type;
    return node;
}

extern AstNode *create_identifier_astnode(Token *t) {
    AstNode *node = create_astnode(ASTNODE_IDENTIFIER, t->start, t->end);
    node->identifier = t->ident;
    return node;
}

extern AstNode *create_interface_decl_astnode(uint32_t start, uint32_t end, Token *name, AstNode *func_signatures)
{
    AstNode *node = create_astnode(ASTNODE_INTERFACE_DECL, start, end);
    node->interface_decl.name = name;
    node->interface_decl.function_signatures = func_signatures;
    return node;
}

extern AstNode *create_return_stmt(uint32_t start, uint32_t end, AstNode *expr)
{
    AstNode *node = create_astnode(ASTNODE_RETURN_STMT, start, end);
    node->return_stmt.expr = expr;
    return node;
}

extern AstNode *create_selector_expr_astnode(uint32_t start, uint32_t end, AstNode *left, AstNode *right)
{
    AstNode *node = create_astnode(ASTNODE_SELECTOR_EXPR, start, end);
    node->selector_expr.left = left;
    node->selector_expr.right = right;
    return node;
}

extern AstNode *create_struct_decl_astnode(uint32_t start, uint32_t end, Token *name, AstNode *fields)
{
    AstNode *node = create_astnode(ASTNODE_STRUCT_DECL, start, end);
    node->struct_decl.name = name;
    node->struct_decl.fields = fields;
    return node;
}

extern AstNode *create_struct_field_astnode(uint32_t start, uint32_t end, Token *name, AstNode *type)
{
    AstNode *node = create_astnode(ASTNODE_STRUCT_FIELD, start, end);
    node->struct_field.name = name;
    node->struct_field.type = type;
    return node;
}

extern AstNode *create_ptr_type_astnode(uint32_t start, uint32_t end, AstNode *base_type)
{
    AstNode *node = create_astnode(ASTNODE_PTR_TYPE, start, end);
    node->ptr_type.base_type = base_type;
    return node;
}

extern AstNode *create_tuple_element_astnode(uint32_t start, uint32_t end, AstNode *ident, AstNode *type)
{
    AstNode *node = create_astnode(ASTNODE_TUPLE_ELEMENT, start, end);
    node->tuple_element.identifier = ident;
    node->tuple_element.type = type;
    return node;
}

extern AstNode *create_tuple_type_astnode(uint32_t start, uint32_t end, AstNode *tuple_elements)
{
    AstNode *node = create_astnode(ASTNODE_TUPLE_TYPE, start, end);
    node->tuple_type.tuple_elements = tuple_elements;
    return node;
}

extern AstNode *create_var_decl_astnode(uint32_t start, uint32_t end, AstNode *ident, AstNode *declared_type, AstNode *init_expr)
{
    AstNode *node = create_astnode(ASTNODE_VAR_DECL, start, end);
    node->var_decl.ident = ident;
    node->var_decl.declared_type = declared_type;
    node->var_decl.init_expr = init_expr;
    return node;
}

// Expressions

extern AstNode *create_binary_expr_astnode(AstNode *left, Token *op, AstNode *right) {
    AstNode *node = create_astnode(ASTNODE_BINARY_EXPR, left->start, right->end);
    node->binary_expr.left = left;
    node->binary_expr.op = op;
    node->binary_expr.right = right;
    return node;
}

extern AstNode *create_func_call_astnode(uint32_t start, uint32_t end, AstNode *func_name, AstNode *args)
{
    AstNode *node = create_astnode(ASTNODE_FUNC_CALL, start, end);
    node->func_call.name = func_name;
    node->func_call.args = args;
    return node;
}



extern AstNode *create_integer_literal_astnode(Token *t) {
    AstNode *node = create_astnode(ASTNODE_NUMERIC_LITERAL, t->start, t->end);
    node->integer_literal = t->integer_literal;
    return node;
}

// Statements

AstNode *create_defer_stmt_astnode()
{
    AstNode *node = create_astnode(ASTNODE_DEFER_STMT, 0, 0);
    return node;
}

AstNode *craete_block_stmt_astnode(uint32_t start, uint32_t end, AstNode *statements)
{
    AstNode *node = create_astnode(ASTNODE_BLOCK_STMT, start, end);
    node->block_stmt.statements = statements;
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

    fprintf(file, "{ \"node\": \"%s\", \"start\": %d, \"end\": %d", astnode_type_string(node->type), node->start, node->end);

    switch (node->type)
    {
        case ASTNODE_ARRAY_TYPE:
            json_node(file, "length", node->array_type.length_expr);
            json_node(file, "base_type", node->array_type.base_type);
            break;

        case ASTNODE_BINARY_EXPR:
            json_node(file, "left", node->binary_expr.left);
            json_token (file, "op", node->binary_expr.op);
            json_node(file, "right", node->binary_expr.right);
            break;

        case ASTNODE_BLOCK_STMT:
            json_node_list(file, "statements", node->block_stmt.statements);
            break;

        case ASTNODE_ENUM_DECL:
            json_token(file, "name", node->enum_decl.name);
            json_node_list(file, "items", node->enum_decl.enum_items);
            break;

        case ASTNODE_ENUM_ITEM:
            json_node(file, "name", node->enum_item.name);
            json_node(file, "expr", node->enum_item.expr);
            break;

        case ASTNODE_FUNC_CALL:
            json_node(file, "function_name", node->func_call.name);
            json_node_list(file, "arguments", node->func_call.args);
            break;

        case ASTNODE_FUNC_DECL:
            json_node(file, "signature", node->func_decl.signature);
            json_node(file, "statements", node->func_decl.statements);
            break;

        case ASTNODE_FUNC_PARAM:
            json_node(file, "name", node->func_param.name);
            json_node(file, "type", node->func_param.type);
            break;
            
        case ASTNODE_FUNC_SIGNATURE:
            json_node(file, "name", node->func_signature.name);
            json_node_list(file, "parameters", node->func_signature.parameters);
            json_node(file, "return_type", node->func_signature.return_type);
            break;

        case ASTNODE_IDENTIFIER:
            fprintf(file, ", \"name\": \"%s\"", interned_string_value(node->identifier));
            break;

        case ASTNODE_INTERFACE_DECL:
            json_token(file, "name", node->interface_decl.name);
            json_node_list(file, "function_signatures", node->interface_decl.function_signatures);
            break;

        case ASTNODE_NUMERIC_LITERAL:
            fprintf(file, ", \"value\": %ld", node->integer_literal);
            break;

        case ASTNODE_PTR_TYPE:
            json_node(file, "base type", node->ptr_type.base_type);
            break;

        case ASTNODE_RETURN_STMT:
            json_node(file, "expr", node->return_stmt.expr);
            break;

        case ASTNODE_SELECTOR_EXPR:
            json_node(file, "left", node->selector_expr.left);
            json_node(file, "right", node->selector_expr.right);
            break;
        
        case ASTNODE_STRUCT_DECL:
            json_token(file, "name", node->struct_decl.name);
            json_node_list(file, "fields" ,node->struct_decl.fields);
            break;

        case ASTNODE_STRUCT_FIELD:
            json_token(file, "name", node->struct_field.name);
            json_node(file, "type", node->struct_field.type);
            break;
        
        case ASTNODE_TUPLE_ELEMENT:
            json_node(file, "ident", node->tuple_element.identifier);
            json_node(file, "type", node->tuple_element.type);
            break;

        case ASTNODE_TUPLE_TYPE:
            json_node_list(file, "elements", node->tuple_type.tuple_elements);
            break;

        case ASTNODE_VAR_DECL:
            json_node(file, "ident", node->var_decl.ident);

            if (node->var_decl.declared_type)
                json_node(file, "declared_type", node->var_decl.declared_type);

            if (node->var_decl.init_expr)
                json_node(file, "init_expr", node->var_decl.init_expr);

            break;

        default:
            fprintf(file, "UNKNOWN (%d)", node->type);
            break;
    }

    fprintf(file, "}");
}
