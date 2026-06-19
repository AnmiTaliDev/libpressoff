/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_MACRO_H
#define PO_MACRO_H

#include "parser.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PO_MACRO_NONE,
    PO_MACRO_MS,
    PO_MACRO_MAN,
    PO_MACRO_MM
} po_macro_package_t;

typedef struct po_macro_handler po_macro_handler_t;

po_macro_handler_t *po_macro_handler_create(po_macro_package_t pkg);
void po_macro_handler_destroy(po_macro_handler_t *handler);

int po_macro_handler_expand(po_macro_handler_t *handler, po_node_t *node);

#ifdef __cplusplus
}
#endif

#endif /* PO_MACRO_H */
