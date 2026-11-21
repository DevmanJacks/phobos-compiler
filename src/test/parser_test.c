/*
 * parser_test.c
 */

#include <string.h>
#include "parser_test.h"
#include "../parser.c"
#include "testing.h"

// Helper functions
static Parser *create_test_parser(char *src) {
    Scanner *s = create_test_scanner(src);
    Parser *p = malloc(sizeof(Parser));
    p->scanner = s;
    p->source_file = s->source_file;

    return p;
}

static bool verify_node(char *fn, AstNode *node, char *expected_output) {
    FILE *tmp = tmpfile();
    print_astnode(tmp, node);

    size_t length = ftell(tmp);
    rewind(tmp);

    char *node_as_string = malloc(length + 1);
    
    if (!node_as_string) {
        perror("verify_node()");
        exit(EOUT_OF_MEMORY);
    }

    fread(node_as_string, length, 1, tmp);
    fclose(tmp);
    
    if (strcmp(node_as_string, expected_output) == 0)
        return true;

    test_failed(fn, "Bad AST node - expected: %s, got: %s", expected_output, node_as_string);
    return false;
}

static void test_create_parser() {
    char *src = "a := 1";
    Parser *p = create_test_parser(src);

    if (p->scanner->source_file->code == (uint8_t *) src) {
        test_passed("create_parser()");
    } else {
        test_failed("create_parser()", "Bad source.");
    }
}

// Expressions

static void test_parse_binary_expr() {
    char *src[] = { "a + 1", "val - 2 * 3", "x / y" };
    char *node_strings[] = { "{ \"node\": \"Binary Expr\", \"start\": 0, \"len\": 5, \"left\": { \"node\": \"Identifier\", \"start\": 0, \"len\": 1, \"name\": \"a\" }, \"op\": { \"Token\": \"ADD\", \"start\": 2, \"len\": 1 }, \"right\": { \"node\": \"Numeric Literal\", \"start\": 4, \"len\": 1, \"value\": 1 }}",
                             "{ \"node\": \"Binary Expr\", \"start\": 0, \"len\": 11, \"left\": { \"node\": \"Identifier\", \"start\": 0, \"len\": 3, \"name\": \"val\" }, \"op\": { \"Token\": \"SUBTRACT\", \"start\": 4, \"len\": 1 }, \"right\": { \"node\": \"Binary Expr\", \"start\": 6, \"len\": 5, \"left\": { \"node\": \"Numeric Literal\", \"start\": 6, \"len\": 1, \"value\": 2 }, \"op\": { \"Token\": \"MULTIPLY\", \"start\": 8, \"len\": 1 }, \"right\": { \"node\": \"Numeric Literal\", \"start\": 10, \"len\": 1, \"value\": 3 }}}",
                             "{ \"node\": \"Binary Expr\", \"start\": 0, \"len\": 5, \"left\": { \"node\": \"Identifier\", \"start\": 0, \"len\": 1, \"name\": \"x\" }, \"op\": { \"Token\": \"DIVIDE\", \"start\": 2, \"len\": 1 }, \"right\": { \"node\": \"Identifier\", \"start\": 4, \"len\": 1, \"name\": \"y\" }}" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_expr(p);
    
        if (!verify_node("parse_binary_expr()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_binary_expr()", num_tests - num_failed);
}

static void test_parse_identifier() {
    char *src[] = { "_", "newIdentifier", "_item", "i", "_var_" };
    char *node_strings[] = { "{ \"node\": \"Identifier\", \"start\": 0, \"len\": 1, \"name\": \"_\" }",
                             "{ \"node\": \"Identifier\", \"start\": 0, \"len\": 13, \"name\": \"newIdentifier\" }",
                             "{ \"node\": \"Identifier\", \"start\": 0, \"len\": 5, \"name\": \"_item\" }",
                             "{ \"node\": \"Identifier\", \"start\": 0, \"len\": 1, \"name\": \"i\" }",
                             "{ \"node\": \"Identifier\", \"start\": 0, \"len\": 5, \"name\": \"_var_\" }" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_expr(p);
    
        if (!verify_node("parse_identifier()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_identifier()", num_tests - num_failed);
}

static void test_parse_number()
{
    char *src[] = { "0", "1", "256" };
    char *node_strings[] = { "{ \"node\": \"Numeric Literal\", \"start\": 0, \"len\": 1, \"value\": 0 }",
                             "{ \"node\": \"Numeric Literal\", \"start\": 0, \"len\": 1, \"value\": 1 }",
                             "{ \"node\": \"Numeric Literal\", \"start\": 0, \"len\": 3, \"value\": 256 }" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_expr(p);
    
        if (!verify_node("parse_number()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_number()", num_tests - num_failed);
}

static void test_parse_selector_expr()
{
    char *src[] = { "a.b" };
    char *node_strings[] = { "{ \"node\": \"Selector Expr\", \"start\": 0, \"len\": 3, \"left\": { \"node\": \"Identifier\", \"start\": 0, \"len\": 1, \"name\": \"a\" }, \"dot\": { \"Token\": \"DOT\", \"start\": 1, \"len\": 1 }, \"ident\": { \"Token\": \"IDENTIFIER\", \"start\": 2, \"len\": 1, \"identifier\": \"b\" }}" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_expr(p);
    
        if (!verify_node("parse_selector_expr()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_selector_expr()", num_tests - num_failed);
}

static void test_parse_func_decl()
{
    char *src[] = { "func Test() { }"};
    char *node_strings[] = { "{ \"node\": \"Function Declaration\", \"start\": 0, \"len\": 15, \"name\": { \"node\": \"Identifier\", \"start\": 5, \"len\": 4, \"name\": \"Test\" }, \"params\": <None>, \"return_type\": <None>, \"statements\": { \"node\": \"Block Statement\", \"start\": 12, \"len\": 3, \"lbrace\": { \"Token\": \"LBRACE\", \"start\": 12, \"len\": 1 }, \"statements\": <None>, \"rbrace\": { \"Token\": \"RBRACE\", \"start\": 14, \"len\": 1 }}}" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_decl(p);
    
        if (!verify_node("parse_func_decl()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_func_decl()", num_tests - num_failed);
}

static void test_parse_type()
{
    char *src[] = { "Int32", "^Int64"};
    char *node_strings[] = { "{ \"node\": \"Identifier\", \"start\": 0, \"len\": 5, \"name\": \"Int32\" }", "{ \"node\": \"Pointer\", \"start\": 0, \"len\": 6, \"base type\": { \"node\": \"Identifier\", \"start\": 1, \"len\": 5, \"name\": \"Int64\" }}" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_type(p);
    
        if (!verify_node("parse_type()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_type()", num_tests - num_failed);
}

static void test_parse_struct_decl()
{
    char *src[] = { "struct Point { x: Int32 y: Int32 }"};
    char *node_strings[] = { "{ \"node\": \"Struct Declaration\", \"start\": 0, \"len\": 34, \"name\": { \"Token\": \"IDENTIFIER\", \"start\": 7, \"len\": 5, \"identifier\": \"Point\" }, \"fields\": [{ \"node\": \"Struct Field\", \"start\": 15, \"len\": 8, \"name\": { \"Token\": \"IDENTIFIER\", \"start\": 15, \"len\": 1, \"identifier\": \"x\" }, \"type\": { \"node\": \"Identifier\", \"start\": 18, \"len\": 5, \"name\": \"Int32\" }}, { \"node\": \"Struct Field\", \"start\": 24, \"len\": 8, \"name\": { \"Token\": \"IDENTIFIER\", \"start\": 24, \"len\": 1, \"identifier\": \"y\" }, \"type\": { \"node\": \"Identifier\", \"start\": 27, \"len\": 5, \"name\": \"Int32\" }}]}" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_decl(p);
    
        if (!verify_node("parse_struct_decl()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_struct_decl()", num_tests - num_failed);
}

static void test_parse_var_decl() {
    char *src[] = { "var x", "var numPlanets = 8" };
    char *node_strings[] = { "{ \"node\": \"Variable Declaration\", \"start\": 0, \"len\": 5, \"ident\": { \"node\": \"Identifier\", \"start\": 4, \"len\": 1, \"name\": \"x\" }}",
                             "{ \"node\": \"Variable Declaration\", \"start\": 0, \"len\": 18, \"ident\": { \"node\": \"Identifier\", \"start\": 4, \"len\": 10, \"name\": \"numPlanets\" }, \"init_expr\": { \"node\": \"Numeric Literal\", \"start\": 17, \"len\": 1, \"value\": 8 }}" };

    int num_tests = sizeof(src) / sizeof(char *);
    int num_failed = 0;

    for (int i = 0; i < num_tests; i++) {
        Parser *p = create_test_parser(src[i]);
    
        AstNode *node = parse_decl(p);
    
        if (!verify_node("parse_var_decl()", node, node_strings[i]))
            num_failed++;
    }

    if (num_tests - num_failed > 0)
        multiple_tests_passed("parse_var_decl()", num_tests - num_failed);
}

extern void parser_test() {
    test_section("Parser");
    test_create_parser();

    test_section("Parser - Expressions");
    test_parse_identifier();
    test_parse_number();
    test_parse_binary_expr();
    test_parse_selector_expr();

    test_section("Parser - Types");
    test_parse_type();

    test_section("Parser - Declarations");
    test_parse_func_decl();
    test_parse_struct_decl();
    test_parse_var_decl();
}