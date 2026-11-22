#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "source.h" // Forward-declare SourceFile

typedef enum {
    DIAG_ERROR,
    DIAG_WARNING,
} DiagSeverity;

typedef struct {
    DiagSeverity severity;
    SourceFile *file;   // Which file the error occurred in (great for multi-file imports!)
    uint32_t start;
    uint32_t end;
    char *message;      // Heap/arena-allocated formatted string
} Diagnostic;

typedef struct {
    Diagnostic *items;
    uint32_t count;
    uint32_t capacity;
    uint32_t error_count;
    bool had_error;
} DiagnosticBag;

extern void diag_init(DiagnosticBag *diagnostic_bag);
void diag_error(DiagnosticBag *bag, SourceFile *file, uint32_t start, uint32_t end, const char *fmt, ...);
void diag_warning(DiagnosticBag *bag, SourceFile *file, uint32_t start, uint32_t end, const char *fmt, ...);
void diag_print_all(const DiagnosticBag *bag);
