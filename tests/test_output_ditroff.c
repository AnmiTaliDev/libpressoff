/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/output.h"

void test_output_ditroff_create(void)
{
    po_output_device_t *dev = po_output_ditroff_create(stdout);
    TEST_ASSERT_NOT_NULL(dev);
    po_output_device_destroy(dev);
}
