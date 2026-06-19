/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/macro.h"

void test_macro_handler_create_ms(void)
{
    po_macro_handler_t *h = po_macro_handler_create(PO_MACRO_MS);
    TEST_ASSERT_NOT_NULL(h);
    po_macro_handler_destroy(h);
}

void test_macro_handler_create_man(void)
{
    po_macro_handler_t *h = po_macro_handler_create(PO_MACRO_MAN);
    TEST_ASSERT_NOT_NULL(h);
    po_macro_handler_destroy(h);
}

void test_macro_handler_create_mm(void)
{
    po_macro_handler_t *h = po_macro_handler_create(PO_MACRO_MM);
    TEST_ASSERT_NOT_NULL(h);
    po_macro_handler_destroy(h);
}

void test_macro_handler_expand_returns_zero(void)
{
    po_macro_handler_t *h = po_macro_handler_create(PO_MACRO_MS);
    int result = po_macro_handler_expand(h, NULL);
    TEST_ASSERT_EQUAL(0, result);
    po_macro_handler_destroy(h);
}
