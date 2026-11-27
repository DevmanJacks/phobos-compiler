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

// Public functions
extern void fatal_error(char *msg, FatalError exit_code);