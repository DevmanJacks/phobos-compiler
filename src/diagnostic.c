/*
 * Handle all errors and warnings from all phases of the Phobos compiler
 */

#include "diagnostic.h"

#define INITIAL_CAPACITY 16

extern void diag_init(DiagnosticBag *diag)
{
    diag->items = malloc(INITIAL_CAPACITY * sizeof(Diagnostic));

    if (!diag->items)
        fatal_error("Unable to create diagnostic bag.", EOUT_OF_MEMORY);

    diag->capacity = INITIAL_CAPACITY;
    diag->count = 0;
    diag->error_count = 0;
    diag->had_error = false;
}