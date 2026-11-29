/*
 * Phobos compiler entry point.
 */

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "scanner.h"
#include "source.h"

static void display_usage() {
    fprintf(stderr, "Usage: pc [-scanonly | -parseonly] <input file>\n");
}

void main(int argc, char **argv) {
    if (argc < 2) {
        display_usage();
        exit(-20);
    }

    // Command line parameters
    bool scan_only = false;
    bool parse_only = false;
    char *filename = NULL;

    for (int i = 1; i < argc; i++) {
        char *arg = *(argv + i);

        if (*arg == '-') {
            if (strcmp(arg, "-scanonly") == 0)
                scan_only = true;
            else if (strcmp(arg, "-parseonly") == 0)
                parse_only = true;
            else
                display_usage();
        } else if (!filename)
            filename = arg;
        else
            display_usage();
    }

    DiagnosticBag diag_bag;
    diag_init(&diag_bag);

    SourceFile *source_file = create_source_file(filename);
    Scanner *scanner = create_scanner(source_file, &diag_bag);
    Parser *parser = create_parser(source_file, scanner, &diag_bag);

    if (scan_only)
    {
        while (scanner->current_token->kind != TOKEN_EOF)
        {
            print_token(stderr, scanner->current_token);
            fprintf(stderr, "\n");
            next_token(scanner);
        }
    }
    else
    {
        parse(parser);

        if (parse_only)
        {
            fprintf(stderr, "{ \"Diagnostics\": [");

            for (int i = 0; i < diag_bag.count; i++)
            {
                Diagnostic d = diag_bag.diags[i];

                if (i > 0)
                    fprintf(stderr, ",");

                fprintf(stderr, "{ \"severity\": \"%s\", \"start\": %u, \"end\": %u, \"message\": \"%s\" }\n", d.severity == DIAG_ERROR ? "error" : "warning", d.start, d.end, d.message);
            }

            fprintf(stderr, "],");
            fprintf(stderr, "\"Declarations\": [");

            for (AstNode *node = source_file->decls; node; node = node->next)
            {
                if (node != source_file->decls)
                    fprintf(stderr, ",");

                print_astnode(stderr, node);
                fprintf(stderr, "\n");
            }

            fprintf(stderr, "]}\n");
            exit(0);
        }

        if (diag_bag.count > 0)
            diag_print_all(&diag_bag);

    }
}

