/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "pressoff/lexer.h"

#define PO_LEXER_BUF_SIZE 256

struct po_lexer {
    const char *input;
    size_t pos;
    size_t len;
    size_t line;
    size_t col;
    po_token_t current;
    po_token_t lookahead;
    int has_lookahead;
};

po_lexer_t *po_lexer_create(const char *input)
{
    po_lexer_t *lexer;

    if (!input) {
        return NULL;
    }

    lexer = calloc(1, sizeof(*lexer));
    if (!lexer) {
        return NULL;
    }

    lexer->input = input;
    lexer->len = strlen(input);
    lexer->pos = 0;
    lexer->line = 1;
    lexer->col = 1;
    lexer->has_lookahead = 0;

    return lexer;
}

void po_lexer_destroy(po_lexer_t *lexer)
{
    if (lexer) {
        free(lexer);
    }
}

static int lexer_eof(const po_lexer_t *lexer)
{
    return lexer->pos >= lexer->len;
}

static char lexer_peek_char(const po_lexer_t *lexer)
{
    if (lexer_eof(lexer)) {
        return '\0';
    }
    return lexer->input[lexer->pos];
}

static void lexer_advance(po_lexer_t *lexer)
{
    if (lexer_eof(lexer)) {
        return;
    }

    if (lexer->input[lexer->pos] == '\n') {
        lexer->line++;
        lexer->col = 1;
    } else {
        lexer->col++;
    }
    lexer->pos++;
}

static void lexer_skip_whitespace(po_lexer_t *lexer)
{
    while (!lexer_eof(lexer) && (lexer_peek_char(lexer) == ' ' || lexer_peek_char(lexer) == '\t')) {
        lexer_advance(lexer);
    }
}

static int lexer_lex_comment(po_lexer_t *lexer)
{
    size_t start_col;
    size_t start_line;
    const char *start;

    if (lexer->input[lexer->pos] != '\\' || lexer->pos + 1 >= lexer->len) {
        return 0;
    }

    if (lexer->input[lexer->pos + 1] != '"') {
        return 0;
    }

    start_col = lexer->col;
    start_line = lexer->line;
    start = lexer->input + lexer->pos;

    lexer_advance(lexer);
    lexer_advance(lexer);

    while (!lexer_eof(lexer) && lexer_peek_char(lexer) != '\n') {
        lexer_advance(lexer);
    }

    lexer->current.type = PO_TOKEN_COMMENT;
    lexer->current.start = start;
    lexer->current.length = (size_t)(lexer->input + lexer->pos - start);
    lexer->current.line = start_line;
    lexer->current.column = start_col;
    return 1;
}

static void lexer_lex_escape(po_lexer_t *lexer)
{
    size_t start_col;
    size_t start_line;
    const char *start;

    start_col = lexer->col;
    start_line = lexer->line;
    start = lexer->input + lexer->pos;

    lexer_advance(lexer);

    if (!lexer_eof(lexer)) {
        char c = lexer_peek_char(lexer);
        if (c == '(' || c == '[') {
            char bracket = c;
            lexer_advance(lexer);
            while (!lexer_eof(lexer) && lexer_peek_char(lexer) != '\n') {
                char endbr = (bracket == '(') ? ')' : ']';
                if (lexer_peek_char(lexer) == endbr) {
                    lexer_advance(lexer);
                    break;
                }
                lexer_advance(lexer);
            }
        } else if (c == '*' || c == 'n' || c == 'f') {
            lexer_advance(lexer);
            if (!lexer_eof(lexer) && lexer_peek_char(lexer) != '\n') {
                lexer_advance(lexer);
            }
        } else if (c == 's') {
            lexer_advance(lexer);
            if (!lexer_eof(lexer) && lexer_peek_char(lexer) != '\n') {
                char nc = lexer_peek_char(lexer);
                if (nc == '+' || nc == '-') {
                    lexer_advance(lexer);
                }
                while (!lexer_eof(lexer) && lexer_peek_char(lexer) != '\n'
                       && isdigit((unsigned char)lexer_peek_char(lexer))) {
                    lexer_advance(lexer);
                }
            }
        } else {
            lexer_advance(lexer);
        }
    }

    lexer->current.type = PO_TOKEN_ESCAPE;
    lexer->current.start = start;
    lexer->current.length = (size_t)(lexer->input + lexer->pos - start);
    lexer->current.line = start_line;
    lexer->current.column = start_col;
}

static void lexer_lex_text(po_lexer_t *lexer)
{
    size_t start_line;
    size_t start_col;
    const char *start;

    start_line = lexer->line;
    start_col = lexer->col;
    start = lexer->input + lexer->pos;

    while (!lexer_eof(lexer) && lexer_peek_char(lexer) != '\n' && lexer_peek_char(lexer) != '\\') {
        lexer_advance(lexer);
    }

    lexer->current.type = PO_TOKEN_TEXT;
    lexer->current.start = start;
    lexer->current.length = (size_t)(lexer->input + lexer->pos - start);
    lexer->current.line = start_line;
    lexer->current.column = start_col;
}

static int lexer_lex_request(po_lexer_t *lexer)
{
    char c;
    size_t start_line;
    size_t start_col;
    const char *start;

    c = lexer_peek_char(lexer);
    if (c != '.' && c != '\'') {
        return 0;
    }

    start_col = lexer->col;
    start_line = lexer->line;

    if (c == '.') {
        lexer->current.type = PO_TOKEN_REQUEST;
    } else {
        lexer->current.type = PO_TOKEN_NOBREAK_REQUEST;
    }

    lexer_advance(lexer);
    start = lexer->input + lexer->pos;

    while (!lexer_eof(lexer) && lexer_peek_char(lexer) != '\n' && lexer_peek_char(lexer) != '\\') {
        lexer_advance(lexer);
    }

    lexer->current.start = start;
    lexer->current.length = (size_t)(lexer->input + lexer->pos - start);
    lexer->current.line = start_line;
    lexer->current.column = start_col;
    return 1;
}

static void lexer_lex_next(po_lexer_t *lexer)
{
    char c;

    while (!lexer_eof(lexer)) {
        c = lexer_peek_char(lexer);

        if (c == '\n') {
            lexer_advance(lexer);
            continue;
        }

        if (c == ' ' || c == '\t') {
            lexer_skip_whitespace(lexer);
            continue;
        }

        if (c == '\\') {
            if (lexer_lex_comment(lexer)) {
                return;
            }
            lexer_lex_escape(lexer);
            return;
        }

        if (lexer_lex_request(lexer)) {
            return;
        }

        lexer_lex_text(lexer);
        return;
    }

    lexer->current.type = PO_TOKEN_EOF;
    lexer->current.start = NULL;
    lexer->current.length = 0;
    lexer->current.line = lexer->line;
    lexer->current.column = lexer->col;
}

const po_token_t *po_lexer_next(po_lexer_t *lexer)
{
    if (!lexer) {
        return NULL;
    }

    if (lexer->has_lookahead) {
        lexer->current = lexer->lookahead;
        lexer->has_lookahead = 0;
        return &lexer->current;
    }

    lexer_lex_next(lexer);
    return &lexer->current;
}

const po_token_t *po_lexer_peek(po_lexer_t *lexer)
{
    if (!lexer) {
        return NULL;
    }

    if (!lexer->has_lookahead) {
        po_token_t saved = lexer->current;
        size_t saved_pos = lexer->pos;
        size_t saved_line = lexer->line;
        size_t saved_col = lexer->col;

        lexer_lex_next(lexer);
        lexer->lookahead = lexer->current;

        lexer->pos = saved_pos;
        lexer->line = saved_line;
        lexer->col = saved_col;
        lexer->current = saved;
        lexer->has_lookahead = 1;
    }

    return &lexer->lookahead;
}
