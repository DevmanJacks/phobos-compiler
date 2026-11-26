/*
 * Handle all errors and warnings from all phases of the Phobos compiler
 */

#define _POSIX_C_SOURCE 200809L
#include <stdarg.h>
#include <string.h>
#include "diagnostic.h"
#include "error.h"

#define DIAGS_LENGTH 10

Diagnostic diags[DIAGS_LENGTH];

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE]; 

extern void diag_init(DiagnosticBag *diagnostics_bag)
{
    diagnostics_bag->diags = diags;
    diagnostics_bag->count = 0;
    diagnostics_bag->error_count = 0;
    diagnostics_bag->has_errors = 0;
}

extern void diag_error(DiagnosticBag *diagnostics_bag, SourceFile *file, uint32_t start, uint32_t end, const char *fmt, ...)
{
    if (diagnostics_bag->count == DIAGS_LENGTH)
    {
        // Diags array full
        diag_print_all(diagnostics_bag);
        fatal_error("Maximum number of errors exceeded.", EMAX_ERRORS_EXCEEDED);
    }

    va_list args;
    va_start(args, fmt);
    vsprintf(buffer, fmt, args);
    va_end(args);

    Diagnostic *diag = &(diagnostics_bag->diags[diagnostics_bag->count++]);
    diag->file = file;
    diag->start = start;
    diag->end = end;
    diag->message = strdup(buffer);
    diag->severity = DIAG_ERROR;
    diagnostics_bag->error_count++;
}

extern void diag_print_all(DiagnosticBag *diagnostics_bag)
{
    for (int i = 0; i < diagnostics_bag->count; i++)
    {
        fprintf(stderr, "%s\n", diags[i].message);
    }
}

extern void diag_warning(DiagnosticBag *diagnostics_bag, SourceFile *file, uint32_t start, uint32_t end, const char *fmt, ...)
{

}