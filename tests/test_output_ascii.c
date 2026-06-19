/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"
#include "pressoff/output.h"
#include "pressoff/formatter.h"

void test_output_ascii_create(void)
{
    po_output_device_t *dev = po_output_ascii_create(stdout);
    TEST_ASSERT_NOT_NULL(dev);
    po_output_device_destroy(dev);
}

void test_output_utf8_create(void)
{
    po_output_device_t *dev = po_output_utf8_create(stdout);
    TEST_ASSERT_NOT_NULL(dev);
    po_output_device_destroy(dev);
}

void test_output_write_node_null(void)
{
    po_output_device_t *dev = po_output_ascii_create(stdout);
    po_formatter_t *fmt = po_formatter_create();

    po_output_write_node(dev, NULL, fmt);
    po_output_write_node(NULL, NULL, fmt);

    po_formatter_destroy(fmt);
    po_output_device_destroy(dev);
}

void test_output_write_text_node(void)
{
    FILE *fp = tmpfile();
    po_output_device_t *dev = po_output_ascii_create(fp);
    po_formatter_t *fmt = po_formatter_create();

    po_node_t *node = po_node_create(PO_NODE_TEXT, "test output");
    po_output_write_node(dev, node, fmt);

    po_node_destroy(node);
    po_formatter_destroy(fmt);
    po_output_device_destroy(dev);
    fclose(fp);
}
