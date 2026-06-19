/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_CONTEXT_H
#define PO_CONTEXT_H

#include <stddef.h>
#include "macro.h"

#ifdef __cplusplus
extern "C" {
#endif

struct po_ctx {
    po_macro_package_t macro_pkg;
    void *reserved;
};

#ifdef __cplusplus
}
#endif

#endif /* PO_CONTEXT_H */
