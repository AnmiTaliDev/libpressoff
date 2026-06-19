/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_PRESSOFF_H
#define PO_PRESSOFF_H

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct po_ctx po_ctx_t;
typedef struct po_doc po_doc_t;

po_ctx_t *po_ctx_create(void);
void po_ctx_destroy(po_ctx_t *ctx);

po_doc_t *po_process_string(po_ctx_t *ctx, const char *input);
po_doc_t *po_process_file(po_ctx_t *ctx, FILE *fp);

void po_doc_print_ascii(const po_doc_t *doc, FILE *fp);
void po_doc_print_utf8(const po_doc_t *doc, FILE *fp);
void po_doc_print_ditroff(const po_doc_t *doc, FILE *fp);
void po_doc_destroy(po_doc_t *doc);

const char *po_version_string(void);
void po_version(int *major, int *minor, int *patch);

#ifdef __cplusplus
}
#endif

#endif /* PO_PRESSOFF_H */
