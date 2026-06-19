/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "pressoff/formatter.h"
#include "pressoff/parser.h"

struct po_formatter {
    int indent;
    int temp_indent;
    po_font_t font;
    po_font_t prev_font;
};

po_font_t po_font_from_char(char c)
{
    switch (c) {
    case 'R': case '1': return PO_FONT_R;
    case 'I': case '2': return PO_FONT_I;
    case 'B': case '3': return PO_FONT_B;
    case '4':          return PO_FONT_BI;
    case 'P':          return PO_FONT_PREV;
    default:           return PO_FONT_R;
    }
}

const char *po_font_name(po_font_t font)
{
    switch (font) {
    case PO_FONT_R:     return "R";
    case PO_FONT_I:     return "I";
    case PO_FONT_B:     return "B";
    case PO_FONT_BI:    return "BI";
    case PO_FONT_PREV:  return "P";
    default:            return "R";
    }
}

po_formatter_t *po_formatter_create(void)
{
    po_formatter_t *f;

    f = calloc(1, sizeof(*f));
    if (!f) {
        return NULL;
    }

    f->indent = 0;
    f->temp_indent = 0;
    f->font = PO_FONT_R;
    f->prev_font = PO_FONT_R;

    return f;
}

void po_formatter_destroy(po_formatter_t *f)
{
    if (f) {
        free(f);
    }
}

void po_formatter_set_indent(po_formatter_t *f, int indent)
{
    if (f) {
        f->indent = indent;
    }
}

void po_formatter_set_temp_indent(po_formatter_t *f, int ti)
{
    if (f) {
        f->temp_indent = ti;
    }
}

void po_formatter_set_font(po_formatter_t *f, po_font_t font)
{
    if (!f) {
        return;
    }

    if (f->font != PO_FONT_PREV) {
        f->prev_font = f->font;
    }

    if (font == PO_FONT_PREV) {
        po_font_t tmp = f->font;
        f->font = f->prev_font;
        f->prev_font = tmp;
    } else {
        f->font = font;
    }
}

void po_formatter_reset(po_formatter_t *f)
{
    if (f) {
        f->indent = 0;
        f->temp_indent = 0;
        f->font = PO_FONT_R;
        f->prev_font = PO_FONT_R;
    }
}

int po_formatter_get_indent(const po_formatter_t *f)
{
    return f ? f->indent : 0;
}

po_font_t po_formatter_get_font(const po_formatter_t *f)
{
    return f ? f->font : PO_FONT_R;
}

void po_formatter_apply_node(po_formatter_t *f, const po_node_t *node)
{
    po_node_arg_t *arg;

    if (!f || !node || node->type != PO_NODE_REQUEST) {
        return;
    }

    if (!node->name) {
        return;
    }

    if (strcmp(node->name, "in") == 0) {
        if (node->args && node->args->type == PO_ARG_INTEGER) {
            f->indent = atoi(node->args->value);
        }
    } else if (strcmp(node->name, "ti") == 0) {
        if (node->args && node->args->type == PO_ARG_INTEGER) {
            f->temp_indent = atoi(node->args->value);
        }
    } else if (strcmp(node->name, "ft") == 0) {
        if (node->args && node->args->value) {
            f->font = po_font_from_char(node->args->value[0]);
            if (f->font != PO_FONT_PREV) {
                f->prev_font = f->font;
            }
        }
    } else if (strcmp(node->name, "mc") == 0) {
        for (arg = node->args; arg; arg = arg->next) {
            if (arg->type == PO_ARG_STRING && strlen(arg->value) > 0) {
                break;
            }
        }
    }
}
