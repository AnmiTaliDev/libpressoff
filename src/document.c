/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <stdio.h>

#include "pressoff/pressoff.h"
#include "pressoff/document.h"
#include "pressoff/output.h"
#include "pressoff/formatter.h"
#include "pressoff/parser.h"

static void output_doc(const po_doc_t *doc, FILE *fp,
                        po_output_device_t *(*create_fn)(FILE *))
{
    po_output_device_t *dev;
    po_formatter_t *fmt;
    const po_node_t *node;

    if (!doc || !fp || !create_fn) {
        return;
    }

    fmt = po_formatter_create();
    if (!fmt) {
        return;
    }

    dev = create_fn(fp);
    if (!dev) {
        po_formatter_destroy(fmt);
        return;
    }

    po_output_write_begin(dev, fmt);

    for (node = doc->root; node; node = node->next) {
        po_output_write_node(dev, node, fmt);
    }

    po_output_write_end(dev);

    po_output_device_destroy(dev);
    po_formatter_destroy(fmt);
}

void po_doc_print_ascii(const po_doc_t *doc, FILE *fp)
{
    output_doc(doc, fp, po_output_ascii_create);
}

void po_doc_print_utf8(const po_doc_t *doc, FILE *fp)
{
    output_doc(doc, fp, po_output_utf8_create);
}

void po_doc_print_ditroff(const po_doc_t *doc, FILE *fp)
{
    output_doc(doc, fp, po_output_ditroff_create);
}

void po_doc_destroy(po_doc_t *doc)
{
    if (doc) {
        if (doc->root) {
            po_node_destroy(doc->root);
        }
        free(doc);
    }
}

const char *po_version_string(void)
{
    return "0.1.0";
}

void po_version(int *major, int *minor, int *patch)
{
    if (major) *major = 0;
    if (minor) *minor = 1;
    if (patch) *patch = 0;
}
