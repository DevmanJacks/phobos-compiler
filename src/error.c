/*
 * Handle errors.
 */

#include <stdio.h>
#include <stdlib.h>
#include "error.h"

extern void fatal_error(char *msg, FatalError exit_code)
{
    perror(msg);
    exit(exit_code);
}

// Error messages
// typedef struct error_def
// {
//     char* msg;
//     int num_args;
// } ErrorDef;

// static ErrorDef error_defs[] = {
//     [ERR_EXPECTED_COLON] = { "Expected ':'.", 0 },
//     [ERR_EXPECTED_COMMA_OR_RPAREN] = { "Expected ',' or ')'", 0 },
//     [ERR_EXPECTED_DECL] = { "Expected 'func', 'struct' or 'var'.", 0 },
//     [ERR_EXPECTED_FUNC] = { "Expected 'func'.", 0 },
//     [ERR_EXPECTED_IDENT] = { "Expected identifier.", 0 },
//     [ERR_EXPECTED_IDENT_OR_RPAREN] = { "Expected identifier or ')'.", 0 },
//     [ERR_EXPECTED_LBRACE] = { "Expected '{'", 0 },
//     [ERR_EXPECTED_LPAREN] = { "Expected '('", 0 },
//     [ERR_EXPECTED_OPERAND] = { "Expected identifier or integer literal.", 0 },
//     [ERR_EXPECTED_PTR] = { "Expected '^'.", 0 },
//     [ERR_EXPECTED_RBRACE] = { "Expected '}'.", 0 },
//     [ERR_EXPECTED_RPAREN] = { "Expected ')'.", 0 },
//     [ERR_EXPECTED_STATEMENT] = { "Expected '{'.}", 0 },
//     [ERR_EXPECTED_STRUCT] = { "Expected 'struct'.", 0 },
//     [ERR_EXPECTED_STRUCT_NAME] = { "Expected struct name.", 0 },
//     [ERR_EXPECTED_TYPE] = { "Expected identifier.", 0 },
//     [ERR_EXPECTED_VAR] = { "Expected 'var'.", 0 },
//     [ERR_UNEXPECTED_EOF_IN_BLOCK] = { "Unexpected end of file in block.", 0 }
// };