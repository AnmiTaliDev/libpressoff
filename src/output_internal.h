/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_OUTPUT_INTERNAL_H
#define PO_OUTPUT_INTERNAL_H

#include <stdio.h>
#include "pressoff/output.h"

struct po_output_device {
    FILE *fp;
    void *ctx;
    po_output_text_fn text_fn;
    po_output_begin_fn begin_fn;
    po_output_end_fn end_fn;
};

#endif
