/*
 * Lexical analyser for the phobos programming language.
 */

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "error.h"
#include "intern.h"
#include "scanner.h"
#include "token.h"

static inline char curr_char(Scanner *s)
{
    if (s->offset >= s->source_file->length)
        return '\0';

    return s->source_file->code[s->offset];
}

static inline void next_char(Scanner *s)
{
    if (curr_char(s) == '\n')
        add_line_start(s->source_file, s->offset + 1);

    if (s->offset < s->source_file->length)
        s->offset++;
}

#define BUFFER_SIZE 128

static Token *scan_ident(Scanner *s)
{
    static char buffer[BUFFER_SIZE];
    int buffer_pos = 0;
    int start = s->offset;

    while (isalnum(curr_char(s)) || curr_char(s) == '_') {
        buffer[buffer_pos++] = curr_char(s);
        next_char(s);
    }

    buffer[buffer_pos] = 0;

    InternedString ident = intern_string(buffer);

    Token *t = create_token(ident < TOKEN_IDENTIFIER ? ident : TOKEN_IDENTIFIER, start, s->offset);
    t->ident = ident;
    return t;
}

static Token *scan_number(Scanner *s)
{
    long value = 0;
    int start = s->offset;

    while (isdigit(curr_char(s))) {
        char digit = curr_char(s) - '0';
        value = value * 10 + digit;
        next_char(s);
    }

    Token *t = create_token(TOKEN_INTEGER_LITERAL, start, s->offset);
    t->integer_literal = value;
    return t;
}

static void skip_whitespace(Scanner *s)
{
    while (curr_char(s) == ' ' || curr_char(s)== '\t' || curr_char(s) == '\n')
        next_char(s);
}

static Token *single_char(Scanner *s, TokenKind kind)
{
    s->current_token = create_token(kind, s->offset, s->offset + 1);
    next_char(s);
    return s->current_token;
}

static Token *single_or_double_char(Scanner *s, char second_char, TokenKind second_char_token_kind, TokenKind kind)
{
    int start = s->offset++;

    if (curr_char(s) == second_char) {
        next_char(s);
        s->current_token = create_token(second_char_token_kind, start, s->offset);
    }
    else
        s->current_token = create_token(kind, start, s->offset);

    return s->current_token;
}

static Token *single_or_double_char_2(Scanner *s, char first_next_char, TokenKind first_next_char_token_kind, char second_next_char, TokenKind second_next_char_token_kind, TokenKind kind)
{
    int start = s->offset++;

    if (curr_char(s) == first_next_char) {
        next_char(s);
        s->current_token = create_token(first_next_char_token_kind, start, s->offset);
    }
    else if (curr_char(s) == second_next_char) {
        next_char(s);
        s->current_token = create_token(second_next_char_token_kind, start, s->offset);
    } else
        s->current_token = create_token(kind, start, s->offset);

    return s->current_token;
}

static Token *divide_or_line_comment(Scanner *s)
{
    int start = s->offset;
    next_char(s);

    if (curr_char(s) == '/')
    {
        next_char(s);

        while (curr_char(s) != '\n' && curr_char(s) != '\0')
            next_char(s);

        if (curr_char(s) == '\n')
        {
            next_char(s);
            s->current_token = next_token(s);
        }
        else
            s->current_token = create_token(TOKEN_EOF, s->offset, s->offset + 1);
    }
    else if (curr_char(s) == '=')
    {
        next_char(s);
        s->current_token = create_token(TOKEN_DIV_ASSIGN, start, s->offset);
    }
    else
        s->current_token = create_token(TOKEN_DIV, start, s->offset);

    return s->current_token;   
}

Token *next_token(Scanner *s)
{
    skip_whitespace(s);

    if (s->offset >= s->source_file->length) {
        if (s->current_token->kind != TOKEN_EOF)
            s->current_token = create_token(TOKEN_EOF, s->offset, s->offset + 1);

        return s->current_token;
    }

    switch (curr_char(s)) {
        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f': case 'g': case 'h': case 'i': case 'j': case 'k': case 'l': case 'm':
        case 'n': case 'o': case 'p': case 'q': case 'r': case 's': case 't': case 'u': case 'v': case 'w': case 'x': case 'y': case 'z':
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F': case 'G': case 'H': case 'I': case 'J': case 'K': case 'L': case 'M':
        case 'N': case 'O': case 'P': case 'Q': case 'R': case 'S': case 'T': case 'U': case 'V': case 'W': case 'X': case 'Y': case 'Z':
        case '_':
            s->current_token = scan_ident(s);
            return s->current_token;

        case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            s->current_token = scan_number(s);
            return s->current_token;

        case '{': return single_char(s, TOKEN_LBRACE);
        case '}': return single_char(s, TOKEN_RBRACE);
        case '[': return single_char(s, TOKEN_LBRACKET);
        case ']': return single_char(s, TOKEN_RBRACKET);
        case '(': return single_char(s, TOKEN_LPAREN);
        case ')': return single_char(s, TOKEN_RPAREN);
        case ',': return single_char(s, TOKEN_COMMA);
        case '.': return single_char(s, TOKEN_DOT);
        case '^': return single_char(s, TOKEN_PTR);

        case ':': return single_or_double_char(s, '=', TOKEN_DECLARE_ASSIGN, TOKEN_COLON);
        case '>': return single_or_double_char(s, '=', TOKEN_GE, TOKEN_GT);
        case '<': return single_or_double_char(s, '=', TOKEN_LE, TOKEN_LT);
        case '=': return single_or_double_char(s, '=', TOKEN_EQ, TOKEN_ASSIGN);
        case '+': return single_or_double_char(s, '=', TOKEN_ADD_ASSIGN, TOKEN_ADD);  
        case '*': return single_or_double_char(s, '=', TOKEN_MUL_ASSIGN, TOKEN_MUL);
        case '!': return single_or_double_char(s, '=', TOKEN_NOT_EQ, TOKEN_NOT);

        case '-': return single_or_double_char_2(s, '>', TOKEN_FUNC_RETURN, '=', TOKEN_SUB_ASSIGN, TOKEN_SUB);

        case '/': return divide_or_line_comment(s);
    }

    // TODO: Need a better way of handling lexical errors
    fprintf(stderr, "Unexpected character \'%c\' in source file.", curr_char(s));
    exit(-10);
}

extern Scanner *create_scanner(SourceFile *source_file, DiagnosticBag *diagnostic_bag)
{
    Scanner *s = malloc(sizeof(Scanner));
    
    if (!s) {
        perror("Unable to create scanner.");
        exit(EOUT_OF_MEMORY);
    }
    
    s->source_file = source_file;
    s->diagnostic_bag = diagnostic_bag;
    s->offset = 0;
    
    s->current_token = 0;
    
    // Initialise the keywords
    token_initialise();
    
    // Prime the scanner
    next_token(s);

    return s;
}

