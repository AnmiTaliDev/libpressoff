/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/formatter.h"

void test_formatter_create_destroy(void)
{
    po_formatter_t *f = po_formatter_create();
    TEST_ASSERT_NOT_NULL(f);
    po_formatter_destroy(f);
}

void test_formatter_defaults(void)
{
    po_formatter_t *f = po_formatter_create();
    TEST_ASSERT_EQUAL(0, po_formatter_get_indent(f));
    TEST_ASSERT_EQUAL(PO_FONT_R, po_formatter_get_font(f));
    po_formatter_destroy(f);
}

void test_formatter_set_indent(void)
{
    po_formatter_t *f = po_formatter_create();
    po_formatter_set_indent(f, 5);
    TEST_ASSERT_EQUAL(5, po_formatter_get_indent(f));
    po_formatter_destroy(f);
}

void test_formatter_set_temp_indent(void)
{
    po_formatter_t *f = po_formatter_create();
    po_formatter_set_temp_indent(f, 3);
    TEST_ASSERT_EQUAL(0, po_formatter_get_indent(f));
    po_formatter_destroy(f);
}

void test_formatter_set_font(void)
{
    po_formatter_t *f = po_formatter_create();
    po_formatter_set_font(f, PO_FONT_B);
    TEST_ASSERT_EQUAL(PO_FONT_B, po_formatter_get_font(f));
    po_formatter_destroy(f);
}

void test_formatter_font_from_char(void)
{
    TEST_ASSERT_EQUAL(PO_FONT_R, po_font_from_char('R'));
    TEST_ASSERT_EQUAL(PO_FONT_R, po_font_from_char('1'));
    TEST_ASSERT_EQUAL(PO_FONT_I, po_font_from_char('I'));
    TEST_ASSERT_EQUAL(PO_FONT_I, po_font_from_char('2'));
    TEST_ASSERT_EQUAL(PO_FONT_B, po_font_from_char('B'));
    TEST_ASSERT_EQUAL(PO_FONT_B, po_font_from_char('3'));
    TEST_ASSERT_EQUAL(PO_FONT_BI, po_font_from_char('4'));
    TEST_ASSERT_EQUAL(PO_FONT_PREV, po_font_from_char('P'));
}

void test_formatter_font_name(void)
{
    TEST_ASSERT_EQUAL_STRING("R", po_font_name(PO_FONT_R));
    TEST_ASSERT_EQUAL_STRING("I", po_font_name(PO_FONT_I));
    TEST_ASSERT_EQUAL_STRING("B", po_font_name(PO_FONT_B));
    TEST_ASSERT_EQUAL_STRING("BI", po_font_name(PO_FONT_BI));
    TEST_ASSERT_EQUAL_STRING("P", po_font_name(PO_FONT_PREV));
}

void test_formatter_reset(void)
{
    po_formatter_t *f = po_formatter_create();
    po_formatter_set_indent(f, 10);
    po_formatter_set_font(f, PO_FONT_B);
    po_formatter_reset(f);
    TEST_ASSERT_EQUAL(0, po_formatter_get_indent(f));
    TEST_ASSERT_EQUAL(PO_FONT_R, po_formatter_get_font(f));
    po_formatter_destroy(f);
}
