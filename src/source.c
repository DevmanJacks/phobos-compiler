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

extern uint32_t line_number_of_offset(SourceFile *source_file, uint32_t offset)
{
    int start = 0;
    int end = source_file->line_starts_count;
    int mid = (end - start) / 2 + start;

    while (true)
    {
        if (offset == source_file->line_starts[mid])
            return mid;

        if (offset < source_file->line_starts[mid])
            end = mid - 1;
        else if (mid == source_file->line_starts_count || offset < source_file->line_starts[mid + 1])
            return mid;
        else
            start = mid;

        mid = (end - start) / 2 + start;
    }
}

extern void write_source_line(SourceFile *source_file, uint32_t line_number, FILE *file)
{
    if (line_number < 1 || line_number > source_file->line_starts_count)
        fatal_error("Line number outside number of lines in file.", ELINE_NUMBER_OUT_OF_RANGE);

    fprintf(file, "%5u ", line_number);

    uint32_t start = source_file->line_starts[line_number - 1];
    uint32_t end = line_number == source_file->line_starts_count ? source_file->length: source_file->line_starts[line_number] - 1;

    for (uint32_t c = start; c <= end; c++)
        fprintf(file, "%c", source_file->code[c]);

    if (source_file->code[end] != '\n')
        fprintf(file, "\n");
}