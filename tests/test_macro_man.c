/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/macro.h"

void test_macro_man_package_type(void)
{
    TEST_ASSERT_EQUAL(0, PO_MACRO_NONE);
    TEST_ASSERT_EQUAL(1, PO_MACRO_MS);
    TEST_ASSERT_EQUAL(2, PO_MACRO_MAN);
    TEST_ASSERT_EQUAL(3, PO_MACRO_MM);
}
