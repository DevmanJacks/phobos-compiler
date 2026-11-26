#pragma once

#include <stdint.h>
#include <stdlib.h>
#include "ast.h"

#define MAX_ERRORS_PER_SOURCE_FILE 10

typedef struct source_file
{
    char    *filename;
    uint8_t *code;
    size_t  length;

    // Line starts for the source file
    int *line_starts;
    int line_starts_count;
    int line_starts_capacity;

    // List of AST nodes after parsing
    AstNode *decls;

    // Link to the next source file in the list
    struct source_file *next;
} SourceFile;

// Public functions
extern void add_line_start(SourceFile *source_file, uint32_t offset);
extern SourceFile *create_source_file(char *filename);
extern SourceFile *create_source_file_from_string(char *code);
extern uint32_t line_number_of_offset(SourceFile *source_file, uint32_t offset);
extern void write_source_line(SourceFile *source_file, uint32_t line_number, FILE *file);
