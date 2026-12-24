#include <stdio.h>
#include <stdlib.h>
#include "utils/arena.h"
#include "utils/fs.h"

#define MB(x) ((x) * 1024 * 1024)

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Error: expected exactly one argument\n");
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  arena_t arena;
  if (!init_arena(&arena, MB(1))) {
    fprintf(stderr, "Error: failed to initialize arena\n");
    return EXIT_FAILURE;
  }

  source_file_t source;
  if (!load_source(&arena, argv[1], &source)) {
    fprintf(stderr, "Error: failed to load source file '%s'\n", argv[1]);
    destroy_arena(&arena);
    return EXIT_FAILURE;
  }

  if (fwrite(source.data, 1, source.size, stdout) != source.size) {
    fprintf(stderr, "Error: failed to write source file to stdout\n");
    destroy_arena(&arena);
    return EXIT_FAILURE;
  }

  destroy_arena(&arena);
  return EXIT_SUCCESS;
}
