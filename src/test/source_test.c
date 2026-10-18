/*
 * source_test.c
 */

#include "../source.c"
#include "source_test.h"
#include "testing.h"

// static void test_add_line() {
//     Source *source = create_source(NULL, (uint8_t *)"var a\nvar b\n", 13);
//     add_line(source, 6);
    
//     if (source->lines) {
//         if (source->lines_length == 2) {
//             if (source->lines[0] == 0 && source->lines[1] == 6) {
//                 test_passed("add_line()");
//             } else {
//                 test_failed("add_line()", "line[0] expected: %d, got: %d, line[1] expected: %d, got: %d", 0, source->lines[0], 6, source->lines[1]);
//             }
//         } else {
//             test_failed("add_line()", "Bad source->lines_length, expected: %ld, got: %ld", 2, source->lines_length);
//         }
//     } else {
//         test_failed("add_line()", "source->lines is NULL");
//     }
// }

static void test_create_source_file() {
    char *filename = "test.p";
    size_t length = 451;         // This needs to be kep in sync with the length of test.p

    SourceFile *source_file = create_source_file(filename);

    if (source_file->filename == filename) {
        if (source_file->length == length) {
            test_passed("create_source_file()");
        } else {
            test_failed("create_source_file()", "Bad length - expected: %ld, got: %ld", length, source_file->length);
        }
    } else {
        test_failed("create_source_file()", "Bad filename - expected: %s, got: %s", filename, source_file->filename);
    }
}

extern void source_test() {
    test_section("Source");
    test_create_source_file();
    //test_add_line();
}