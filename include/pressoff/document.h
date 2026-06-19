/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_DOCUMENT_H
#define PO_DOCUMENT_H

#include <stddef.h>
#include "parser.h"

#ifdef __cplusplus
extern "C" {
#endif

struct po_doc {
    po_node_t *root;
};

#ifdef __cplusplus
}
#endif

#endif /* PO_DOCUMENT_H */
