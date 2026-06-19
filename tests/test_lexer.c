/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/lexer.h"

void test_lexer_create_null(void)
{
    po_lexer_t *lexer = po_lexer_create(NULL);
    TEST_ASSERT_NULL(lexer);
}

void test_lexer_create_empty(void)
{
    po_lexer_t *lexer = po_lexer_create("");
    TEST_ASSERT_NOT_NULL(lexer);
    po_lexer_destroy(lexer);
}

void test_lexer_eof_immediately(void)
{
    po_lexer_t *lexer = po_lexer_create("");
    const po_token_t *tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_EOF, tok->type);
    po_lexer_destroy(lexer);
}

void test_lexer_text_token(void)
{
    po_lexer_t *lexer = po_lexer_create("hello");
    const po_token_t *tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_TEXT, tok->type);
    TEST_ASSERT_EQUAL(5, tok->length);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("hello", tok->start, 5);
    po_lexer_destroy(lexer);
}

void test_lexer_request_token(void)
{
    po_lexer_t *lexer = po_lexer_create(".TH 1");
    const po_token_t *tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_REQUEST, tok->type);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("TH 1", tok->start, 4);
    po_lexer_destroy(lexer);
}

void test_lexer_nobreak_request(void)
{
    po_lexer_t *lexer = po_lexer_create("'sp 2");
    const po_token_t *tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_NOBREAK_REQUEST, tok->type);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("sp 2", tok->start, 4);
    po_lexer_destroy(lexer);
}

void test_lexer_comment(void)
{
    po_lexer_t *lexer = po_lexer_create("\\\" this is a comment\nhello");
    const po_token_t *tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_COMMENT, tok->type);
    tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_TEXT, tok->type);
    po_lexer_destroy(lexer);
}

void test_lexer_escape_font(void)
{
    po_lexer_t *lexer = po_lexer_create("\\fBhello");
    const po_token_t *tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_ESCAPE, tok->type);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("\\fB", tok->start, 3);
    po_lexer_destroy(lexer);
}

void test_lexer_peek(void)
{
    po_lexer_t *lexer = po_lexer_create("first\nsecond");
    const po_token_t *tok = po_lexer_peek(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_TEXT, tok->type);
    tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(PO_TOKEN_TEXT, tok->type);
    TEST_ASSERT_EQUAL_CHAR_ARRAY("first", tok->start, 5);
    po_lexer_destroy(lexer);
}

void test_lexer_line_numbers(void)
{
    po_lexer_t *lexer = po_lexer_create("line1\nline2");
    const po_token_t *tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(1, tok->line);
    tok = po_lexer_next(lexer);
    TEST_ASSERT_EQUAL(2, tok->line);
    po_lexer_destroy(lexer);
}
