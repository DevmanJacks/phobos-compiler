#pragma once

#include "ast.h"
#include "scanner.h"

typedef struct parser
{
    SourceFile    *source_file;
    Scanner       *scanner;
    DiagnosticBag *diagnostic_bag;
} Parser;

// Public functions
extern Parser *create_parser(SourceFile *source_file, Scanner *s, DiagnosticBag *diagnostic_bag);
extern bool has_errors(Parser *p);
extern void ouput_errors(Parser *p, FILE *file);
extern void parse(Parser* p);
