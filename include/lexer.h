#ifndef FLC_LEXER_H
#define FLC_LEXER_H

#include "utils/string.h"
#include <stddef.h>

typedef enum token_type_t {
  TOKEN_EOF,
} token_type_t;

typedef struct token_t {
  token_type_t type;
  string_view_t lexeme;
} token_t;

typedef struct lexer_t {
  string_view_t source;
  size_t starting_position;
  size_t current_position;
} lexer_t;

// Initializes the lexer with the given source code.
void lexer_init(lexer_t *lexer, string_view_t source);

// Returns the next token from the source code.
token_t lexer_next_token(lexer_t *lexer);

#endif
