#pragma once

#include "diagnostic.h"
#include "source.h"
#include "token.h"

typedef struct Scanner {
    SourceFile    *source_file;
    DiagnosticBag *diagnostic_bag;

    uint32_t offset;
    
    Token *current_token;
} Scanner;

// Public functions
extern Scanner *create_scanner(SourceFile *source_file, DiagnosticBag *diagnostic_bag);
extern Token *next_token(Scanner *s);