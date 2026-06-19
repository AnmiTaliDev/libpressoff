/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "pressoff/output.h"
#include "pressoff/parser.h"
#include "pressoff/formatter.h"
#include "output_internal.h"

static void indent_write(FILE *fp, int indent)
{
    for (int i = 0; i < indent; i++) {
        fputc(' ', fp);
    }
}

static void ascii_text_fn(void *ctx, const char *text, size_t len, po_formatter_t *fmt)
{
    FILE *fp = (FILE *)ctx;
    int indent;

    indent = fmt ? po_formatter_get_indent(fmt) : 0;
    indent_write(fp, indent);
    fwrite(text, 1, len, fp);
}

static void ascii_begin_fn(void *ctx, po_formatter_t *fmt)
{
    (void)ctx;
    (void)fmt;
}

static void ascii_end_fn(void *ctx)
{
    FILE *fp = (FILE *)ctx;
    fputc('\n', fp);
}

static void utf8_text_fn(void *ctx, const char *text, size_t len, po_formatter_t *fmt)
{
    ascii_text_fn(ctx, text, len, fmt);
}

static void utf8_begin_fn(void *ctx, po_formatter_t *fmt)
{
    (void)ctx;
    (void)fmt;
}

static void utf8_end_fn(void *ctx)
{
    FILE *fp = (FILE *)ctx;
    fputc('\n', fp);
}

po_output_device_t *po_output_ascii_create(FILE *fp)
{
    po_output_device_t *dev;

    dev = calloc(1, sizeof(*dev));
    if (!dev) {
        return NULL;
    }

    dev->fp = fp;
    dev->ctx = fp;
    dev->text_fn = ascii_text_fn;
    dev->begin_fn = ascii_begin_fn;
    dev->end_fn = ascii_end_fn;

    return dev;
}

po_output_device_t *po_output_utf8_create(FILE *fp)
{
    po_output_device_t *dev;

    dev = calloc(1, sizeof(*dev));
    if (!dev) {
        return NULL;
    }

    dev->fp = fp;
    dev->ctx = fp;
    dev->text_fn = utf8_text_fn;
    dev->begin_fn = utf8_begin_fn;
    dev->end_fn = utf8_end_fn;

    return dev;
}

void po_output_device_destroy(po_output_device_t *dev)
{
    if (dev) {
        free(dev);
    }
}

void po_output_write_node(po_output_device_t *dev, const po_node_t *node, po_formatter_t *fmt)
{
    if (!dev || !node) {
        return;
    }

    switch (node->type) {
    case PO_NODE_TEXT:
        if (node->name && dev->text_fn) {
            dev->text_fn(dev->ctx, node->name, strlen(node->name), fmt);
        }
        break;
    case PO_NODE_ESCAPE:
        if (node->name && strcmp(node->name, "\\fI") == 0) {
            po_formatter_set_font(fmt, PO_FONT_I);
        } else if (node->name && strcmp(node->name, "\\fB") == 0) {
            po_formatter_set_font(fmt, PO_FONT_B);
        } else if (node->name && strcmp(node->name, "\\fR") == 0) {
            po_formatter_set_font(fmt, PO_FONT_R);
        } else if (node->name && strcmp(node->name, "\\fP") == 0) {
            po_formatter_set_font(fmt, PO_FONT_PREV);
        }
        break;
    case PO_NODE_REQUEST:
        if (node->name) {
            po_formatter_apply_node(fmt, node);
        }
        break;
    case PO_NODE_BLOCK:
        break;
    }
}

void po_output_write_begin(po_output_device_t *dev, po_formatter_t *fmt)
{
    if (dev && dev->begin_fn) {
        dev->begin_fn(dev->ctx, fmt);
    }
}

void po_output_write_end(po_output_device_t *dev)
{
    if (dev && dev->end_fn) {
        dev->end_fn(dev->ctx);
    }
}
