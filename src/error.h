/*
 * Handle all types of compile errors
 */

 #pragma once
 
// Fatal errors
typedef enum fatal_errors {
    EOUT_OF_MEMORY = 1,
    EUNABLE_TO_OPEN_FILE,
    EUNABLE_TO_READ_SOURCE,
    ELINE_NUMBER_OUT_OF_RANGE,
    EMAX_ERRORS_EXCEEDED
} FatalError;

// Error codes
typedef enum
{
    // Syntax Errors
    ERR_EXPECTED_COLON,
    ERR_EXPECTED_COMMA_OR_RPAREN,
    ERR_EXPECTED_DECL,
    ERR_EXPECTED_FUNC,
    ERR_EXPECTED_IDENT,
    ERR_EXPECTED_IDENT_OR_RPAREN,
    ERR_EXPECTED_LPAREN,
    ERR_EXPECTED_LBRACE,
    ERR_EXPECTED_OPERAND,
    ERR_EXPECTED_PTR,
    ERR_EXPECTED_RBRACE,
    ERR_EXPECTED_RPAREN,
    ERR_EXPECTED_STATEMENT,
    ERR_EXPECTED_STRUCT,
    ERR_EXPECTED_STRUCT_NAME,
    ERR_EXPECTED_TYPE,
    ERR_EXPECTED_VAR,
    ERR_UNEXPECTED_EOF_IN_BLOCK
} ErrorCode;

// Public functions
extern void fatal_error(char *msg, FatalError exit_code);