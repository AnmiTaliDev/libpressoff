/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/preproc.h"

void test_preproc_tbl_create_destroy(void)
{
    po_preprocessor_t *pp = po_preprocessor_create(PO_PREPROC_TBL);
    TEST_ASSERT_NOT_NULL(pp);
    po_preprocessor_destroy(pp);
}

void test_preproc_tbl_process_null(void)
{
    po_preprocessor_t *pp = po_preprocessor_create(PO_PREPROC_TBL);
    po_node_t *result = po_preprocessor_process(pp, NULL);
    TEST_ASSERT_NULL(result);
    po_preprocessor_destroy(pp);
}
