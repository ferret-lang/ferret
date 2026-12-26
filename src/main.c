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

  token_array_t token_array;
  if (!lex_source(string_view_from_cstr(source.data), &arena, &token_array)) {
    return EXIT_FAILURE;
  }

  for (int i = 0; i < token_array.size; i++) {
    token_t token = token_array.tokens[i];
    printf("Token %d: type=%d, value='%.*s'\n", i, token.type, (int)token.lexeme.size, token.lexeme.data);
  }

  destroy_arena(&arena);
  return EXIT_SUCCESS;
}
