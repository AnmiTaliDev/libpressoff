/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#ifndef PO_PARSER_H
#define PO_PARSER_H

#include <stddef.h>

#include "lexer.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    PO_NODE_REQUEST,
    PO_NODE_TEXT,
    PO_NODE_ESCAPE,
    PO_NODE_BLOCK
} po_node_type_t;

typedef enum {
    PO_ARG_NONE,
    PO_ARG_STRING,
    PO_ARG_INTEGER,
    PO_ARG_FLOAT
} po_arg_type_t;

typedef struct po_node_arg {
    po_arg_type_t type;
    char *value;
    struct po_node_arg *next;
} po_node_arg_t;

typedef struct po_node {
    po_node_type_t type;
    char *name;
    po_node_arg_t *args;
    struct po_node *child;
    struct po_node *next;
} po_node_t;

typedef struct po_parser po_parser_t;

po_parser_t *po_parser_create(po_lexer_t *lexer);
void po_parser_destroy(po_parser_t *parser);

po_node_t *po_parser_parse(po_parser_t *parser);

po_node_t *po_node_create(po_node_type_t type, const char *name);
void po_node_destroy(po_node_t *node);
const char *po_node_type_name(po_node_type_t type);

#ifdef __cplusplus
}
#endif

#endif /* PO_PARSER_H */
