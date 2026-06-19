/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_PREPROC_H
#define PO_PREPROC_H

#include "parser.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PO_PREPROC_NONE,
    PO_PREPROC_TBL,
    PO_PREPROC_EQN,
    PO_PREPROC_PIC
} po_preproc_type_t;

typedef struct po_preprocessor po_preprocessor_t;

po_preprocessor_t *po_preprocessor_create(po_preproc_type_t type);
void po_preprocessor_destroy(po_preprocessor_t *preproc);

po_node_t *po_preprocessor_process(po_preprocessor_t *preproc, const po_node_t *block);

#ifdef __cplusplus
}
#endif

#endif /* PO_PREPROC_H */
