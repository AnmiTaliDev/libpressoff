/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "pressoff/context.h"
#include "pressoff/parser.h"
#include "pressoff/lexer.h"
#include "pressoff/document.h"
#include "pressoff/pressoff.h"

po_ctx_t *po_ctx_create(void)
{
    po_ctx_t *ctx;

    ctx = calloc(1, sizeof(*ctx));
    if (!ctx) {
        return NULL;
    }

    ctx->macro_pkg = PO_MACRO_NONE;

    return ctx;
}

void po_ctx_destroy(po_ctx_t *ctx)
{
    if (ctx) {
        free(ctx);
    }
}

po_doc_t *po_process_string(po_ctx_t *ctx, const char *input)
{
    po_lexer_t *lexer;
    po_parser_t *parser;
    po_node_t *root;
    po_doc_t *doc;

    (void)ctx;

    if (!input) {
        return NULL;
    }

    lexer = po_lexer_create(input);
    if (!lexer) {
        return NULL;
    }

    parser = po_parser_create(lexer);
    if (!parser) {
        po_lexer_destroy(lexer);
        return NULL;
    }

    root = po_parser_parse(parser);
    po_parser_destroy(parser);
    po_lexer_destroy(lexer);

    if (!root) {
        return NULL;
    }

    doc = calloc(1, sizeof(*doc));
    if (!doc) {
        po_node_destroy(root);
        return NULL;
    }

    doc->root = root;
    return doc;
}

po_doc_t *po_process_file(po_ctx_t *ctx, FILE *fp)
{
    char *buf = NULL;
    size_t cap = 4096;
    size_t len = 0;
    po_doc_t *doc;

    if (!fp) {
        return NULL;
    }

    buf = malloc(cap);
    if (!buf) {
        return NULL;
    }

    while (!feof(fp) && !ferror(fp)) {
        size_t space = cap - len - 1;
        size_t n;

        if (space < 1024) {
            char *tmp;
            cap *= 2;
            tmp = realloc(buf, cap);
            if (!tmp) {
                free(buf);
                return NULL;
            }
            buf = tmp;
            space = cap - len - 1;
        }

        n = fread(buf + len, 1, space, fp);
        if (n == 0) {
            break;
        }
        len += n;
    }
    buf[len] = '\0';

    doc = po_process_string(ctx, buf);
    free(buf);
    return doc;
}
