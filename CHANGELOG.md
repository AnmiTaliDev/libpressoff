# Changelog

## [0.1.0] — 2026-06-19

### Added
- Lexer: tokenization of roff input (requests, escape sequences, text lines, comments)
- Parser: AST construction from token stream
- Text formatting: indentation (`.in`, `.ti`), font selection (`.ft`, `\f`), margin control (`.mc`)
- Macro packages: ms (basic cover, paragraph, heading), man (basic structure), mm (basic memorandum)
- Preprocessors: tbl (table), eqn (equation), pic (diagram) — basic support
- Output devices: ASCII/UTF-8 terminal output, ditroff-compatible intermediate output
- CMake build system with static and shared library targets
- pkg-config support (`pressoff.pc`)
- CMake target export for `find_package(pressoff)`
- Unity-based test suite with per-module test files
