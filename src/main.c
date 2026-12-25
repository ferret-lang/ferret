#include "lexer.h"
#include "utils/arena.h"
#include "utils/fs.h"
#include "utils/string.h"
#include <stdio.h>
#include <stdlib.h>

#define MB(x) ((x) * 1024 * 1024)

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Error: expected exactly one argument\n");
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  arena_t arena;
  if (!arena_init(&arena, MB(1))) {
    fprintf(stderr, "Error: failed to initialize arena\n");
    return EXIT_FAILURE;
  }

  source_file_t source;
  if (!fs_load_source(&arena, argv[1], &source)) {
    fprintf(stderr, "Error: failed to load source file '%s'\n", argv[1]);
    destroy_arena(&arena);
    return EXIT_FAILURE;
  }

  lexer_t lexer;
  lexer_init(&lexer, string_view_from_cstr(source.data));

  token_t token;
  while ((token = lexer_next_token(&lexer)).type != TOKEN_EOF) {
    string_view_print(token.lexeme);
  }

  destroy_arena(&arena);
  return EXIT_SUCCESS;
}
