/* SPDX-FileCopyrightText: AnmiTaliDev <anmitalidev@nuros.org>
 * SPDX-License-Identifier: GPL-3.0-only */

#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_lexer_create_null(void);
void test_lexer_create_empty(void);
void test_lexer_eof_immediately(void);
void test_lexer_text_token(void);
void test_lexer_request_token(void);
void test_lexer_nobreak_request(void);
void test_lexer_comment(void);
void test_lexer_escape_font(void);
void test_lexer_peek(void);
void test_lexer_line_numbers(void);

void test_parser_empty_input(void);
void test_parser_single_text(void);
void test_parser_request_with_args(void);
void test_parser_multiple_nodes(void);
void test_parser_escape_node(void);
void test_parser_node_type_name(void);

void test_formatter_create_destroy(void);
void test_formatter_defaults(void);
void test_formatter_set_indent(void);
void test_formatter_set_temp_indent(void);
void test_formatter_set_font(void);
void test_formatter_font_from_char(void);
void test_formatter_font_name(void);
void test_formatter_reset(void);

void test_macro_handler_create_ms(void);
void test_macro_handler_create_man(void);
void test_macro_handler_create_mm(void);
void test_macro_handler_expand_returns_zero(void);

void test_macro_man_package_type(void);

void test_macro_mm_enum_values(void);

void test_preproc_tbl_create_destroy(void);
void test_preproc_tbl_process_null(void);

void test_preproc_eqn_create_destroy(void);

void test_preproc_pic_create_destroy(void);

void test_output_ascii_create(void);
void test_output_utf8_create(void);
void test_output_write_node_null(void);
void test_output_write_text_node(void);

void test_output_ditroff_create(void);

int main(int argc, const char *argv[])
{
    const char *filter = (argc > 1) ? argv[1] : NULL;

    UnityBegin(filter);

    RUN_TEST(test_lexer_create_null);
    RUN_TEST(test_lexer_create_empty);
    RUN_TEST(test_lexer_eof_immediately);
    RUN_TEST(test_lexer_text_token);
    RUN_TEST(test_lexer_request_token);
    RUN_TEST(test_lexer_nobreak_request);
    RUN_TEST(test_lexer_comment);
    RUN_TEST(test_lexer_escape_font);
    RUN_TEST(test_lexer_peek);
    RUN_TEST(test_lexer_line_numbers);

    RUN_TEST(test_parser_empty_input);
    RUN_TEST(test_parser_single_text);
    RUN_TEST(test_parser_request_with_args);
    RUN_TEST(test_parser_multiple_nodes);
    RUN_TEST(test_parser_escape_node);
    RUN_TEST(test_parser_node_type_name);

    RUN_TEST(test_formatter_create_destroy);
    RUN_TEST(test_formatter_defaults);
    RUN_TEST(test_formatter_set_indent);
    RUN_TEST(test_formatter_set_temp_indent);
    RUN_TEST(test_formatter_set_font);
    RUN_TEST(test_formatter_font_from_char);
    RUN_TEST(test_formatter_font_name);
    RUN_TEST(test_formatter_reset);

    RUN_TEST(test_macro_handler_create_ms);
    RUN_TEST(test_macro_handler_create_man);
    RUN_TEST(test_macro_handler_create_mm);
    RUN_TEST(test_macro_handler_expand_returns_zero);

    RUN_TEST(test_macro_man_package_type);

    RUN_TEST(test_macro_mm_enum_values);

    RUN_TEST(test_preproc_tbl_create_destroy);
    RUN_TEST(test_preproc_tbl_process_null);

    RUN_TEST(test_preproc_eqn_create_destroy);

    RUN_TEST(test_preproc_pic_create_destroy);

    RUN_TEST(test_output_ascii_create);
    RUN_TEST(test_output_utf8_create);
    RUN_TEST(test_output_write_node_null);
    RUN_TEST(test_output_write_text_node);

    RUN_TEST(test_output_ditroff_create);

    return UnityEnd();
}
