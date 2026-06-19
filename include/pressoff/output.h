/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_OUTPUT_H
#define PO_OUTPUT_H

#include <stdio.h>

#include "parser.h"
#include "formatter.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct po_output_device po_output_device_t;

typedef void (*po_output_text_fn)(void *ctx, const char *text, size_t len, po_formatter_t *fmt);
typedef void (*po_output_begin_fn)(void *ctx, po_formatter_t *fmt);
typedef void (*po_output_end_fn)(void *ctx);

po_output_device_t *po_output_ascii_create(FILE *fp);
po_output_device_t *po_output_utf8_create(FILE *fp);
po_output_device_t *po_output_ditroff_create(FILE *fp);

void po_output_device_destroy(po_output_device_t *dev);

void po_output_write_node(po_output_device_t *dev, const po_node_t *node, po_formatter_t *fmt);
void po_output_write_begin(po_output_device_t *dev, po_formatter_t *fmt);
void po_output_write_end(po_output_device_t *dev);

#ifdef __cplusplus
}
#endif

#endif /* PO_OUTPUT_H */
