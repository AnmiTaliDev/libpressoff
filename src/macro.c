/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>

#include "pressoff/macro.h"
#include "pressoff/parser.h"

struct po_macro_handler {
    po_macro_package_t package;
};

po_macro_handler_t *po_macro_handler_create(po_macro_package_t pkg)
{
    po_macro_handler_t *handler;

    handler = calloc(1, sizeof(*handler));
    if (!handler) {
        return NULL;
    }

    handler->package = pkg;
    return handler;
}

void po_macro_handler_destroy(po_macro_handler_t *handler)
{
    if (handler) {
        free(handler);
    }
}

int po_macro_handler_expand(po_macro_handler_t *handler, po_node_t *node)
{
    (void)handler;
    (void)node;
    return 0;
}
