#include "utils/fs.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

bool fs_load_source(arena_t *arena, const char *path, source_file_t *source) {
  if (!arena || !arena->buffer || !path || !source)
    return false;

  *source = (source_file_t){ 0 };

  FILE *file = fopen(path, "rb");
  if (!file)
    return false;

  bool ok = false;
  char *data = NULL;

  if (fseek(file, 0, SEEK_END) != 0)
    goto cleanup;

  long size = ftell(file);
  if (size < 0)
    goto cleanup;

  if (fseek(file, 0, SEEK_SET) != 0)
    goto cleanup;

  data = arena_alloc(arena, (size_t)size + 1);
  if (!data)
    goto cleanup;

  size_t file_size = (size_t)size;
  if (fread(data, 1, file_size, file) != file_size || ferror(file))
    goto cleanup;

  data[file_size] = '\0';

  source->data = data;
  source->size = file_size;
  ok = true;

cleanup:
  if (fclose(file) != 0)
    ok = false;

  // Unset the source if loading failed to avoid dangling pointers.
  if (!ok)
    *source = (source_file_t){ 0 };

  return ok;
}
