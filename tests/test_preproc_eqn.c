/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/preproc.h"

void test_preproc_eqn_create_destroy(void)
{
    po_preprocessor_t *pp = po_preprocessor_create(PO_PREPROC_EQN);
    TEST_ASSERT_NOT_NULL(pp);
    po_preprocessor_destroy(pp);
}
