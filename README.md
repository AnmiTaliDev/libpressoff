# libpressoff

Backend library for a roff typesetting processor.

**libpressoff** provides tokenization, parsing, text formatting, macro package support, preprocessor support,
and output device handling for roff-formatted documents.

## License

This project is licensed under the GNU General Public License v3.0 only (GPL-3.0-only).

## Building

### Prerequisites

- CMake 3.16 or later
- C11-compatible compiler
- Unity test framework (fetched automatically via CMake FetchContent)

### Build

```sh
cmake -B build -S .
cmake --build build
```

### Install

```sh
cmake --install build --prefix /usr/local
```

### Tests

```sh
cd build
ctest
```

### Using in Your Project

#### CMake (find_package)

```cmake
find_package(pressoff REQUIRED)
target_link_libraries(your_target PRIVATE pressoff::pressoff)
```

#### pkg-config

```sh
pkg-config --cflags --libs pressoff
```

## Basic Usage

```c
#include <pressoff/pressoff.h>

int main(void) {
    po_ctx_t *ctx = po_ctx_create();
    if (!ctx) return 1;

    const char *input = ".ft B\nHello, **world**!\n";
    po_doc_t *doc = po_process_string(ctx, input);

    if (doc) {
        po_doc_print_utf8(doc, stdout);
        po_doc_destroy(doc);
    }

    po_ctx_destroy(ctx);
    return 0;
}
```

## Supported Features

### Lexer
- Request lines (`.` and `'`)
- Escape sequences (`\` followed by identifier)
- Text lines
- Comments (`\"`)

### Parser
- AST construction from token stream
- Request argument parsing

### Text Formatting
- Indentation (`.in`, `.ti`)
- Font selection (`.ft`, `\f`)
- Margin control (`.mc`)

### Macro Packages
- **ms**: basic cover page, paragraph, heading support
- **man**: basic man page structure
- **mm**: basic memorandum structure

### Preprocessors
- **tbl**: table preprocessor (basic support)
- **eqn**: equation preprocessor (basic support)
- **pic**: diagram preprocessor (basic support)

### Output Devices
- ASCII/UTF-8 terminal output
- Intermediate ditroff-compatible output
