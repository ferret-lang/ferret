#ifndef FCL_FS_H
#define FCL_FS_H

#include "utils/arena.h"
#include <stddef.h>

typedef struct source_file_t {
  char *data;
  size_t size;
} source_file_t;

/**
 * Loads the contents of the file into
 * the memory allocated by the arena.
 */
bool load_source(arena_t *arena, const char *path, source_file_t *source);

#endif
