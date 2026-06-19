/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_FORMATTER_H
#define PO_FORMATTER_H

#include <stddef.h>

typedef struct po_node po_node_t;

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PO_FONT_R,
    PO_FONT_I,
    PO_FONT_B,
    PO_FONT_BI,
    PO_FONT_PREV
} po_font_t;

po_font_t po_font_from_char(char c);
const char *po_font_name(po_font_t font);

typedef struct po_formatter po_formatter_t;

po_formatter_t *po_formatter_create(void);
void po_formatter_destroy(po_formatter_t *f);

void po_formatter_set_indent(po_formatter_t *f, int indent);
void po_formatter_set_temp_indent(po_formatter_t *f, int ti);
void po_formatter_set_font(po_formatter_t *f, po_font_t font);
void po_formatter_reset(po_formatter_t *f);

int po_formatter_get_indent(const po_formatter_t *f);
po_font_t po_formatter_get_font(const po_formatter_t *f);

void po_formatter_apply_node(po_formatter_t *f, const po_node_t *node);

#ifdef __cplusplus
}
#endif

#endif /* PO_FORMATTER_H */
