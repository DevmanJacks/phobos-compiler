#pragma once

#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include "intern.h"

typedef enum
{
	TOKEN_CASE = 0,
    TOKEN_CONST = 5,
    TOKEN_DEFER = 11,
    TOKEN_ELSE = 17,
    TOKEN_ENUM = 22,
    TOKEN_FUNC = 27,
    TOKEN_FOR = 32,
    TOKEN_IF = 36,
    TOKEN_IMPORT = 39,
    TOKEN_INTERFACE = 46,
	TOKEN_RETURN = 56,
    TOKEN_STRUCT = 63,
	TOKEN_SWITCH = 70,
    TOKEN_VAR = 77,
    TOKEN_WHILE = 81,

    TOKEN_IDENTIFIER,
    TOKEN_INTEGER_LITERAL,

    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_LBRACKET,
    TOKEN_RBRACKET,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
	TOKEN_COLON,
	TOKEN_COMMA,
	TOKEN_DOT,
	TOKEN_NOT,
	TOKEN_FUNC_RETURN,
	TOKEN_PTR,

    // Multiplication precedence
	TOKEN_BINARY_OP_START,
	TOKEN_MUL_START = TOKEN_BINARY_OP_START,
	TOKEN_MUL = TOKEN_MUL_START,
	TOKEN_DIV,
	TOKEN_MOD,
	TOKEN_LSHIFT,
	TOKEN_RSHIFT,
	TOKEN_BITWISE_AND,
	TOKEN_MUL_END = TOKEN_BITWISE_AND,

	// Addition precedence
	TOKEN_ADD_START,
	TOKEN_ADD = TOKEN_ADD_START,
	TOKEN_SUB,
	TOKEN_BITWISE_OR,
	TOKEN_XOR,
	TOKEN_ADD_END = TOKEN_XOR,

	// Comparative precedence
	TOKEN_CMP_START,
	TOKEN_EQ = TOKEN_CMP_START,
	TOKEN_NOT_EQ,
	TOKEN_LT,
	TOKEN_LE,
	TOKEN_GT,
	TOKEN_GE,
	TOKEN_CMP_END = TOKEN_GE,

    TOKEN_AND,
	TOKEN_OR,
	TOKEN_BINARY_OP_END = TOKEN_OR,

    // Assignment operators
	TOKEN_ASSIGN_OP_START,
	TOKEN_ASSIGN = TOKEN_ASSIGN_OP_START,
	TOKEN_DECLARE_ASSIGN,
	TOKEN_ADD_ASSIGN,
	TOKEN_SUB_ASSIGN,
	TOKEN_MUL_ASSIGN,
	TOKEN_DIV_ASSIGN,
	TOKEN_MOD_ASSIGN,
	TOKEN_LSHIFT_ASSIGN,
	TOKEN_RSHIFT_ASSIGN,
	TOKEN_BITWISE_AND_ASSIGN,
    TOKEN_BITWISE_OR_ASSIGN,
	TOKEN_BITWISE_NOT_ASSIGN,
    TOKEN_XOR_ASSIGN,
	TOKEN_ASSIGN_OP_END = TOKEN_XOR_ASSIGN,

    TOKEN_EOF
} TokenKind;

typedef struct
{
    TokenKind kind;
    uint32_t start;
	uint32_t end;

    union {
        InternedString ident;
        uint64_t integer_literal;
    };
} Token;

// Inline functions
static inline bool is_binary_op(Token *token) { return TOKEN_BINARY_OP_START <= token->kind && token->kind <= TOKEN_BINARY_OP_END; }

// Public functions
extern Token *create_token(TokenKind kind, uint32_t start, uint32_t end);
extern unsigned int operator_precedence(Token *op_token);
extern void print_token(FILE *file, Token *t);
extern void token_initialise();
extern char *token_kind_string(TokenKind kind);