#include "utils/fs.h"
#include <stdbool.h>
#include <stdio.h>

bool load_source(arena_t *arena, const char *path, source_file_t *source) {
  if (!arena || !arena->buffer || !path || !source)
    return false;

  *source = (source_file_t){ 0 };

  FILE *file = fopen(path, "rb");
  if (!file)
    return false;

  if (fseek(file, 0, SEEK_END) != 0) {
    fclose(file);
    return false;
  }
  long size = ftell(file);
  rewind(file);

  char *data = arena_alloc(arena, (size_t)size + 1);
  if (!data) {
    fclose(file);
    return false;
  }

  size_t bytes_read = fread(data, 1, (size_t)size, file);
  bool ok = (bytes_read == (size_t)size && !ferror(file));
  if (fclose(file) != 0)
    ok = false;
  if (!ok)
    return false;

  data[size] = '\0';
  source->data = data;
  source->size = (size_t)size;
  return true;
}
