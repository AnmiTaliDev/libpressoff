/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_LEXER_H
#define PO_LEXER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PO_TOKEN_NONE,
    PO_TOKEN_REQUEST,
    PO_TOKEN_NOBREAK_REQUEST,
    PO_TOKEN_TEXT,
    PO_TOKEN_ESCAPE,
    PO_TOKEN_COMMENT,
    PO_TOKEN_EOF
} po_token_type_t;

typedef struct {
    po_token_type_t type;
    const char *start;
    size_t length;
    size_t line;
    size_t column;
} po_token_t;

typedef struct po_lexer po_lexer_t;

po_lexer_t *po_lexer_create(const char *input);
void po_lexer_destroy(po_lexer_t *lexer);

const po_token_t *po_lexer_next(po_lexer_t *lexer);
const po_token_t *po_lexer_peek(po_lexer_t *lexer);

#ifdef __cplusplus
}
#endif

#endif /* PO_LEXER_H */
