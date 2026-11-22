/*
 * source_test.c
 */

#include "../source.c"
#include "source_test.h"
#include "testing.h"

static void test_create_source_file()
{
    char *filename = "test.p";
    size_t length = 223;         // This needs to be kep in sync with the length of test.p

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
}