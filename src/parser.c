/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

#include "pressoff/parser.h"
#include "pressoff/lexer.h"

struct po_parser {
    po_lexer_t *lexer;
};

po_parser_t *po_parser_create(po_lexer_t *lexer)
{
    po_parser_t *parser;

    if (!lexer) {
        return NULL;
    }

    parser = calloc(1, sizeof(*parser));
    if (!parser) {
        return NULL;
    }

    parser->lexer = lexer;
    return parser;
}

void po_parser_destroy(po_parser_t *parser)
{
    if (parser) {
        free(parser);
    }
}

static char *token_dup(const po_token_t *tok)
{
    char *s;

    if (!tok || tok->length == 0) {
        return NULL;
    }

    s = malloc(tok->length + 1);
    if (!s) {
        return NULL;
    }

    memcpy(s, tok->start, tok->length);
    s[tok->length] = '\0';
    return s;
}

static char *po_strdup(const char *s)
{
    char *d;
    size_t n;

    if (!s) {
        return NULL;
    }

    n = strlen(s) + 1;
    d = malloc(n);
    if (d) {
        memcpy(d, s, n);
    }
    return d;
}

static po_node_arg_t *arg_create(po_arg_type_t type, const char *value)
{
    po_node_arg_t *arg;

    arg = calloc(1, sizeof(*arg));
    if (!arg) {
        return NULL;
    }

    arg->type = type;
    if (value) {
        arg->value = po_strdup(value);
    }
    return arg;
}

static void arg_list_destroy(po_node_arg_t *arg)
{
    po_node_arg_t *next;

    while (arg) {
        next = arg->next;
        free(arg->value);
        free(arg);
        arg = next;
    }
}

po_node_t *po_node_create(po_node_type_t type, const char *name)
{
    po_node_t *node;

    node = calloc(1, sizeof(*node));
    if (!node) {
        return NULL;
    }

    node->type = type;
    if (name) {
        node->name = po_strdup(name);
    }

    return node;
}

void po_node_destroy(po_node_t *node)
{
    po_node_t *next;

    while (node) {
        next = node->next;
        arg_list_destroy(node->args);
        if (node->child) {
            po_node_destroy(node->child);
        }
        free(node->name);
        free(node);
        node = next;
    }
}

const char *po_node_type_name(po_node_type_t type)
{
    switch (type) {
    case PO_NODE_REQUEST: return "request";
    case PO_NODE_TEXT:    return "text";
    case PO_NODE_ESCAPE:  return "escape";
    case PO_NODE_BLOCK:   return "block";
    default:              return "unknown";
    }
}

static po_node_arg_t *parse_request_args(const char *line)
{
    po_node_arg_t *head = NULL;
    po_node_arg_t *tail = NULL;
    po_node_arg_t *arg;
    const char *p;
    char buf[256];
    size_t bi;

    p = line;
    while (*p && isspace((unsigned char)*p)) {
        p++;
    }

    while (*p) {
        bi = 0;
        if (*p == '"') {
            p++;
            while (*p && *p != '"' && *p != '\n' && bi < sizeof(buf) - 1) {
                buf[bi++] = *p++;
            }
            buf[bi] = '\0';
            if (*p == '"') p++;
            arg = arg_create(PO_ARG_STRING, buf);
        } else {
            while (*p && !isspace((unsigned char)*p) && bi < sizeof(buf) - 1) {
                buf[bi++] = *p++;
            }
            buf[bi] = '\0';

            if (bi == 0) {
                break;
            }

            {
                int is_int = 1;
                int has_dot = 0;
                for (size_t k = 0; k < bi; k++) {
                    if (buf[k] == '-' && k == 0) continue;
                    if (buf[k] == '.') {
                        if (has_dot) { is_int = 0; break; }
                        has_dot = 1;
                        is_int = 0;
                        continue;
                    }
                    if (!isdigit((unsigned char)buf[k])) {
                        is_int = 0;
                        break;
                    }
                }
                if (is_int) {
                    arg = arg_create(PO_ARG_INTEGER, buf);
                } else if (has_dot) {
                    arg = arg_create(PO_ARG_FLOAT, buf);
                } else {
                    arg = arg_create(PO_ARG_STRING, buf);
                }
            }
        }

        if (arg) {
            if (tail) {
                tail->next = arg;
            } else {
                head = arg;
            }
            tail = arg;
        }

        while (*p && isspace((unsigned char)*p)) {
            p++;
        }
    }

    return head;
}

static po_node_t *parse_request(po_parser_t *parser, const po_token_t *tok)
{
    po_node_t *node;
    char *line;

    (void)parser;

    line = token_dup(tok);
    if (!line) {
        return NULL;
    }

    node = po_node_create(PO_NODE_REQUEST, NULL);

    {
        char *sp = line;
        while (*sp && !isspace((unsigned char)*sp)) sp++;
        if (*sp) {
            *sp = '\0';
        }
    }

    node->name = po_strdup(line);

    {
        const char *args_start = tok->start;
        while (args_start < tok->start + tok->length && !isspace((unsigned char)*args_start)) {
            args_start++;
        }
        if (args_start < tok->start + tok->length) {
            node->args = parse_request_args(args_start);
        }
    }

    free(line);
    return node;
}

static po_node_t *parse_escape(po_parser_t *parser, const po_token_t *tok)
{
    po_node_t *node;
    char *esc;

    (void)parser;

    esc = token_dup(tok);
    if (!esc) {
        return NULL;
    }

    node = po_node_create(PO_NODE_ESCAPE, esc);
    free(esc);
    return node;
}

static po_node_t *parse_text(po_parser_t *parser, const po_token_t *tok)
{
    po_node_t *node;
    char *text;

    (void)parser;

    text = token_dup(tok);
    if (!text) {
        return NULL;
    }

    node = po_node_create(PO_NODE_TEXT, text);
    free(text);
    return node;
}

po_node_t *po_parser_parse(po_parser_t *parser)
{
    po_node_t *head = NULL;
    po_node_t *tail = NULL;
    po_node_t *node;
    const po_token_t *tok;

    while (1) {
        tok = po_lexer_next(parser->lexer);
        if (!tok || tok->type == PO_TOKEN_EOF) {
            break;
        }

        if (tok->type == PO_TOKEN_COMMENT) {
            continue;
        }

        switch (tok->type) {
        case PO_TOKEN_REQUEST:
        case PO_TOKEN_NOBREAK_REQUEST:
            node = parse_request(parser, tok);
            break;
        case PO_TOKEN_ESCAPE:
            node = parse_escape(parser, tok);
            break;
        case PO_TOKEN_TEXT:
            node = parse_text(parser, tok);
            break;
        default:
            node = NULL;
            break;
        }

        if (node) {
            if (tail) {
                tail->next = node;
            } else {
                head = node;
            }
            tail = node;
        }
    }

    return head;
}
