#include "lexer.h"

void lexer_init(lexer_t *lexer, string_view_t source) {
  *lexer = (lexer_t){
    .source = source,
    .starting_position = 0,
    .current_position = 0
  };
}

token_t lexer_next_token(lexer_t *lexer) {
  return (token_t){
    .type = TOKEN_EOF,
    .lexeme = string_view_from_empty()
  };
}
