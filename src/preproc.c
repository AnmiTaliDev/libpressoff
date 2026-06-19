/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>

#include "pressoff/preproc.h"
#include "pressoff/parser.h"

struct po_preprocessor {
    po_preproc_type_t type;
};

po_preprocessor_t *po_preprocessor_create(po_preproc_type_t type)
{
    po_preprocessor_t *pp;

    pp = calloc(1, sizeof(*pp));
    if (!pp) {
        return NULL;
    }

    pp->type = type;
    return pp;
}

void po_preprocessor_destroy(po_preprocessor_t *preproc)
{
    if (preproc) {
        free(preproc);
    }
}

po_node_t *po_preprocessor_process(po_preprocessor_t *preproc, const po_node_t *block)
{
    (void)preproc;
    (void)block;
    return NULL;
}
