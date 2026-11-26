/*
 * Parser for Phobos language.
 */

#include "parser.h"

#include <assert.h>
#include <stdarg.h>
#include <stdbool.h>

#include "error.h"
#include "scanner.h"
#include "source.h"

static AstNode *parse_func_params(Parser *p);
static AstNode* parse_operand(Parser* p);
static AstNode* parse_primary(Parser* p);
static AstNode *parse_statement(Parser *p);
static AstNode* parse_type(Parser* p);
static bool token_is_decl(Parser *p);

extern Parser *create_parser(SourceFile *source_file, Scanner *s, DiagnosticBag *diagnostic_bag)
{
    Parser *p = malloc(sizeof(Parser));
    
    if (!s)
        fatal_error("Unable to create parser.", EOUT_OF_MEMORY);

    p->source_file = source_file;
    p->scanner = s;
    p->diagnostic_bag = diagnostic_bag;

    return p;
}

static inline Token* curr_token(Parser* p)
{
    return p->scanner->current_token;
}

static inline bool current_token_is_kind(Parser* p, TokenKind kind)
{
    return p->scanner->current_token->kind == kind;
}

static bool expect_token(Parser* p, TokenKind kind, Token** found_token)
{
    if (current_token_is_kind(p, kind))
    {
        if (found_token)
            *found_token = p->scanner->current_token;

        next_token(p->scanner);
        return true;
    }

    // TODO: Handle unexpected token
    return false;
}

static bool match_token(Parser* p, TokenKind kind)
{
    if (current_token_is_kind(p, kind))
    {
        next_token(p->scanner);
        return true;
    }

    return false;
}

// You do not need to include EOF explicitly as we will stop at end of file.
static void skip_to_token(Parser *p, TokenKind *stop_tokens, int num_stop_tokens)
{

}

static inline void skip_token(Parser* p) { next_token(p->scanner); }

/* Expressions */

AstNode* parse_binary_expr(Parser* p, unsigned int precidence_level)
{
    AstNode* expr = parse_operand(p);

    while (is_binary_op(curr_token(p)))
    {
        if (operator_precedence(curr_token(p)) > precidence_level)
        {
            Token* op = curr_token(p);
            next_token(p->scanner);
            expr = create_binary_expr_astnode(expr, op, parse_binary_expr(p, operator_precedence(op)));
        }
        else
        {
            break;
        }
    }

    return expr;
}

static AstNode* parse_identifier(Parser* p)
{
    if (current_token_is_kind(p, TOKEN_IDENTIFIER))
    {
        AstNode* node = create_identifier_astnode(p->scanner->current_token);
        next_token(p->scanner);
        return node;
    }

    diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected identifier.");
}

static AstNode* parse_operand(Parser* p)
{
    AstNode* expr = parse_primary(p);

    while (current_token_is_kind(p, TOKEN_DOT))
    {
        Token* dot = curr_token(p);
        Token* ident = next_token(p->scanner);

        if (!current_token_is_kind(p, TOKEN_IDENTIFIER))
        {
            diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected identifier.");
        }

        expr = create_selector_expr_astnode(expr, dot, ident);
        next_token(p->scanner);
    }

    return expr;
}

static AstNode* parse_primary(Parser* p)
{
    AstNode* node;

    if (current_token_is_kind(p, TOKEN_IDENTIFIER))
    {
        node = parse_identifier(p);
    }
    else if (current_token_is_kind(p, TOKEN_INTEGER_LITERAL))
    {
        node = create_integer_literal_astnode(p->scanner->current_token);
        next_token(p->scanner);
    }
    else
    {
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected identifier or integer literal.");
    }

    return node;
}

static AstNode* parse_expr(Parser* p)
{
    return parse_binary_expr(p, 0);
}

/* Statements */

static AstNode *parse_block_stmt(Parser *p)
{
    Token *lbrace;

    if (!expect_token(p, TOKEN_LBRACE, &lbrace))
    {
        // This should never happen
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected '{'.");
    }

    AstNode *statements = NULL;
    AstNode *last = NULL;

    while (!current_token_is_kind(p, TOKEN_RBRACE) && !current_token_is_kind(p, TOKEN_EOF))
    {
        AstNode *statement = parse_statement(p);

        if (statements)
            last->next = statement;
        else
            statements = statement;
            
        last = statement;
    }

    Token *rbrace = NULL;

    if (!expect_token(p, TOKEN_RBRACE, &rbrace))
    {
        
        if (current_token_is_kind(p, TOKEN_EOF))
        {
            rbrace = curr_token(p);
            diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Unexpected end of file in block.");
        }
        else
            diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected '}'.");
    }

    return create_block_stmt_astnode(lbrace, statements, rbrace);
}

static AstNode *parse_statement(Parser *p)
{
    if (!current_token_is_kind(p, TOKEN_LBRACE))
    {
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected '{'.");

        while (!current_token_is_kind(p, TOKEN_LBRACE) && !current_token_is_kind(p, TOKEN_EOF))
            next_token(p->scanner);
    }

    switch (curr_token(p)->kind)
    {
        case TOKEN_LBRACE:
            return parse_block_stmt(p);
    }

    return NULL;
}

/* Types */

static AstNode *parse_pointer(Parser *p)
{
    Token *ptr;

    if (!expect_token(p, TOKEN_PTR, &ptr))
    {
        // This should never happen
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected '^'.");
    }

    return create_ptr_type_astnode(ptr, parse_type(p));
}

static AstNode* parse_type(Parser* p)
{
    switch (curr_token(p)->kind)
    {
        case TOKEN_IDENTIFIER:
            return parse_identifier(p);

        case TOKEN_PTR:
            return parse_pointer(p);

        default:
            diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected identifier or '^'.");
    }
}

/* Declarations */

static AstNode *parse_const_decl(Parser *p)
{
    Token *const_keyword;
}

static AstNode* parse_func_decl(Parser* p)
{
    Token* func;

    if (!expect_token(p, TOKEN_FUNC, &func))
    {
        // This should never happen
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected 'func'.");
    }

    AstNode* name = parse_operand(p);

    if (name->type == ASTNODE_IDENTIFIER || name->type == ASTNODE_SELECTOR_EXPR)
    {
        AstNode *params = parse_func_params(p);
        AstNode *return_type = NULL;

        if (match_token(p, TOKEN_FUNC_RETURN))
        {
            // TODO: Allow multiple return types via a tuple
            return_type = parse_type(p);
        }

        AstNode *stmts = parse_block_stmt(p);

        return create_func_decl_astnode(func, name, params, return_type, stmts);
    }
    else
    {
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected identifier.");

        // TODO: Get back to a valid state
    }

    return NULL;
}

static AstNode *parse_func_params(Parser *p)
{
    if (expect_token(p, TOKEN_LPAREN, NULL))
    {
        AstNode* params = NULL;
        AstNode *last = NULL;

        while (!current_token_is_kind(p, TOKEN_RPAREN) && !current_token_is_kind(p, TOKEN_EOF))
        {
            Token* ident_token;

            if (expect_token(p, TOKEN_IDENTIFIER, &ident_token))
            {
                if (expect_token(p, TOKEN_COLON, NULL))
                {
                    AstNode *type = parse_type(p);
                    AstNode *param = create_func_param_astnode(ident_token, type);

                    if (params)
                        last->next = param;
                    else
                        params = param;

                    last = param;

                    if (!current_token_is_kind(p, TOKEN_COMMA) && !current_token_is_kind(p, TOKEN_RPAREN))
                    {
                        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected ',' or ')'.");

                        TokenKind stop_tokens[2] = { TOKEN_COMMA, TOKEN_RPAREN };
                        skip_to_token(p, stop_tokens, 2);
                    }

                    if (match_token(p, TOKEN_COMMA))
                    {
                        if (!current_token_is_kind(p, TOKEN_IDENTIFIER))
                        {
                            diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected identifier.");
                                                    
                            TokenKind stop_tokens[2] = { TOKEN_IDENTIFIER, TOKEN_RPAREN };
                            skip_to_token(p, stop_tokens, 2);
                        }
                    }
                }
                else
                {
                    diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected ':'.");

                    // TODO: Recover to workable position
                }
            }
            else
            {
                diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected identifier or ')'.");

                // TODO: Recover to workable position
            }

        }

        if (expect_token(p, TOKEN_RPAREN, NULL))
        {
            return params;
        }
        else
        {
            diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected ')'.");
            TokenKind stop_token[] = { TOKEN_RPAREN };
            skip_to_token(p, stop_token, 1);
        }
    }
    else
    {
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected '('.)");

        // TODO: Get back to a valid state
    }
}

static AstNode *parse_struct_decl(Parser *p)
{
    Token* struct_token;

    if (!expect_token(p, TOKEN_STRUCT, &struct_token))
    {
        // This should never happen
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected 'struct'.");
    }

    Token *name;

    if (expect_token(p, TOKEN_IDENTIFIER, &name))
    {
        if (expect_token(p, TOKEN_LBRACE, NULL))
        {
            AstNode *fields = NULL;
            AstNode *last = NULL;

            while (current_token_is_kind(p, TOKEN_IDENTIFIER))
            {
                Token *name = curr_token(p);
                next_token(p->scanner);

                if (expect_token(p, TOKEN_COLON, NULL))
                {
                    AstNode *type = parse_type(p);
                    AstNode *field = create_struct_field_astnode(name, type);

                    if (fields)
                        last->next = field;
                    else
                        fields = field;

                    last = field;
                }
                else
                {
                    diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected ':'.");
                }
            }

            Token *rbrace = NULL;

            if (expect_token(p, TOKEN_RBRACE, &rbrace))
            {
                return create_struct_decl_astnode(struct_token, name, fields, rbrace);
            }
            else
            {
                diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected '}'.");
                TokenKind stop_tokens[] = { TOKEN_RBRACE };
                skip_to_token(p, stop_tokens, 1);
            }
        }
        else
        {
            diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected '{'.");
        }
    }
    else
    {
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected struct name.");
    }

    return NULL;
}

static AstNode *parse_var_decl(Parser* p)
{
    Token* var;

    if (!expect_token(p, TOKEN_VAR, &var))
    {
        // This should never happen
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected 'var'.");
    }

    Token* ident_token;

    if (expect_token(p, TOKEN_IDENTIFIER, &ident_token))
    {
        AstNode* ident = create_identifier_astnode(ident_token);
        AstNode* declared_type = NULL;

        if (match_token(p, TOKEN_COLON))
        {
            declared_type = parse_type(p);
        }

        if (current_token_is_kind(p, TOKEN_ASSIGN))
        {
            next_token(p->scanner);

            AstNode* init_expr = parse_expr(p);
            return create_var_decl_astnode(var, ident, declared_type, init_expr);
        }
        else
            return create_var_decl_astnode(var, ident, declared_type, NULL);
    }
    else
    {
        // TODO: Log error and recover
    }

    return NULL;
}

static bool token_is_decl(Parser *p)
{
    switch (curr_token(p)->kind)
    {
        case TOKEN_FUNC:
        case TOKEN_STRUCT:
        case TOKEN_VAR:
            return true;

        default:
            return false;
    }
}

static AstNode *parse_decl(Parser* p)
{
    if (!token_is_decl(p))
    {
        diag_error(p->diagnostic_bag, p->source_file, curr_token(p)->start, curr_token(p)->end, "Expected 'func', 'struct' or 'var'.");

        while (!token_is_decl(p) && !current_token_is_kind(p, TOKEN_EOF))
            next_token(p->scanner);
    }

    switch (curr_token(p)->kind)
    {
        case TOKEN_FUNC:
            return parse_func_decl(p);

        case TOKEN_STRUCT:
            return parse_struct_decl(p);

        case TOKEN_VAR:
            return parse_var_decl(p);
    }

    // We must be at end of file
    return NULL;
}

// Make sure that the source file decls is null before calling this function
extern void parse(Parser *p)
{
    p->source_file->decls = NULL;
    AstNode *last = NULL;

    while (!current_token_is_kind(p, TOKEN_EOF))
    {
        AstNode *decl = parse_decl(p);

        if (!decl)
            break; // Only happens if recovery hit TOKEN_EOF

        if (last)
            last->next = decl;
        else
            p->source_file->decls = decl;

        last = decl;
    }
}

