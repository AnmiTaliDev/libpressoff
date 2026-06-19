/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/macro.h"

void test_macro_mm_enum_values(void)
{
    TEST_ASSERT_EQUAL(3, PO_MACRO_MM);
}
