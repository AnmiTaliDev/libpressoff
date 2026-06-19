/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "pressoff/output.h"
#include "pressoff/parser.h"
#include "pressoff/formatter.h"
#include "output_internal.h"

static void ditroff_text_fn(void *ctx, const char *text, size_t len, po_formatter_t *fmt)
{
    FILE *fp = (FILE *)ctx;
    po_font_t font;

    font = fmt ? po_formatter_get_font(fmt) : PO_FONT_R;
    fprintf(fp, "x font %s\n", po_font_name(font));
    fprintf(fp, "t");
    fwrite(text, 1, len, fp);
    fputc('\n', fp);
}

static void ditroff_begin_fn(void *ctx, po_formatter_t *fmt)
{
    FILE *fp = (FILE *)ctx;
    int indent;

    indent = fmt ? po_formatter_get_indent(fmt) : 0;
    if (indent > 0) {
        fprintf(fp, "H %d\n", indent);
    }
}

static void ditroff_end_fn(void *ctx)
{
    FILE *fp = (FILE *)ctx;
    fputc('\n', fp);
}

po_output_device_t *po_output_ditroff_create(FILE *fp)
{
    po_output_device_t *dev;

    dev = calloc(1, sizeof(*dev));
    if (!dev) {
        return NULL;
    }

    dev->fp = fp;
    dev->ctx = fp;
    dev->text_fn = ditroff_text_fn;
    dev->begin_fn = ditroff_begin_fn;
    dev->end_fn = ditroff_end_fn;

    return dev;
}
