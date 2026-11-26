/*
 * Source code file handling for the Phobos compiler
 */

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "error.h"
#include "source.h"

#define INITIAL_LINE_STARTS_LENGTH 128

extern void add_line_start(SourceFile *source_file, uint32_t offset)
{
    if (source_file->line_starts_count == source_file->line_starts_capacity)
    {
        fprintf(stderr, "FATAL: No more available line starts entry.");
        exit(-1);
    }

    source_file->line_starts[source_file->line_starts_count++] = offset;
}

extern SourceFile *create_source_file(char *filename)
{
    struct stat statbuf;

    if (stat(filename, &statbuf))
        fatal_error(filename, EUNABLE_TO_OPEN_FILE);

    FILE *file = fopen(filename, "rb");

    if (!file)
        fatal_error(filename, EUNABLE_TO_OPEN_FILE);

    SourceFile *source_file = malloc(sizeof(SourceFile));

    if (!source_file)
        fatal_error("Unable to allocate memory for source file.", EOUT_OF_MEMORY);

    char *code = malloc(statbuf.st_size + 1);

    if (!code)
        fatal_error("Unable to allocate memory for source code.", EOUT_OF_MEMORY);

    size_t bytes_read = fread(code, 1, statbuf.st_size, file);

    if (bytes_read != (size_t)statbuf.st_size && ferror(file))
        fatal_error("Unable to read entire source file.", EUNABLE_TO_READ_SOURCE);

    fclose(file);
    code[bytes_read] = '\0';

    source_file->filename = filename;
    source_file->code = code;
    source_file->length = bytes_read;

    source_file->line_starts = malloc(sizeof(int) * INITIAL_LINE_STARTS_LENGTH);

    if (!source_file->line_starts)
        fatal_error("Unable to allocate memory for line starts.", EOUT_OF_MEMORY);
    
    source_file->line_starts_capacity = INITIAL_LINE_STARTS_LENGTH;
    source_file->line_starts[0] = 0;
    source_file->line_starts_count = 1;

    source_file->decls = NULL;

    return source_file;
}

extern SourceFile *create_source_file_from_string(char *code)
{
    SourceFile *source_file = malloc(sizeof(SourceFile));

    if (!source_file)
        fatal_error("Unable to allocate memory for source file.", EOUT_OF_MEMORY);

    source_file->filename = "";
    source_file->code = code;
    source_file->length = strlen(code);
    source_file->decls = NULL;

    return source_file;
}
