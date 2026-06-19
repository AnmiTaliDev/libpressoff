/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/lexer.h"
#include "pressoff/parser.h"

static po_node_t *parse_string(const char *input)
{
    po_lexer_t *lexer = po_lexer_create(input);
    po_parser_t *parser = po_parser_create(lexer);
    po_node_t *root = po_parser_parse(parser);
    po_parser_destroy(parser);
    po_lexer_destroy(lexer);
    return root;
}

void test_parser_empty_input(void)
{
    po_node_t *root = parse_string("");
    TEST_ASSERT_NULL(root);
}

void test_parser_single_text(void)
{
    po_node_t *root = parse_string("hello");
    TEST_ASSERT_NOT_NULL(root);
    TEST_ASSERT_EQUAL(PO_NODE_TEXT, root->type);
    TEST_ASSERT_EQUAL_STRING("hello", root->name);
    TEST_ASSERT_NULL(root->next);
    po_node_destroy(root);
}

void test_parser_request_with_args(void)
{
    po_node_t *root = parse_string(".sp 2");
    TEST_ASSERT_NOT_NULL(root);
    TEST_ASSERT_EQUAL(PO_NODE_REQUEST, root->type);
    TEST_ASSERT_EQUAL_STRING("sp", root->name);
    TEST_ASSERT_NOT_NULL(root->args);
    TEST_ASSERT_EQUAL(PO_ARG_INTEGER, root->args->type);
    TEST_ASSERT_EQUAL_STRING("2", root->args->value);
    po_node_destroy(root);
}

void test_parser_multiple_nodes(void)
{
    po_node_t *root = parse_string("hello\nworld");
    TEST_ASSERT_NOT_NULL(root);
    TEST_ASSERT_EQUAL(PO_NODE_TEXT, root->type);
    TEST_ASSERT_EQUAL_STRING("hello", root->name);
    TEST_ASSERT_NOT_NULL(root->next);
    TEST_ASSERT_EQUAL(PO_NODE_TEXT, root->next->type);
    TEST_ASSERT_EQUAL_STRING("world", root->next->name);
    TEST_ASSERT_NULL(root->next->next);
    po_node_destroy(root);
}

void test_parser_escape_node(void)
{
    po_node_t *root = parse_string("\\fB");
    TEST_ASSERT_NOT_NULL(root);
    TEST_ASSERT_EQUAL(PO_NODE_ESCAPE, root->type);
    TEST_ASSERT_EQUAL_STRING("\\fB", root->name);
    po_node_destroy(root);
}

void test_parser_node_type_name(void)
{
    TEST_ASSERT_EQUAL_STRING("request", po_node_type_name(PO_NODE_REQUEST));
    TEST_ASSERT_EQUAL_STRING("text", po_node_type_name(PO_NODE_TEXT));
    TEST_ASSERT_EQUAL_STRING("escape", po_node_type_name(PO_NODE_ESCAPE));
    TEST_ASSERT_EQUAL_STRING("block", po_node_type_name(PO_NODE_BLOCK));
}
