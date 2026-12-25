#include "utils/arena.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

bool arena_init(arena_t *arena, size_t capacity) {
  if (!arena)
    return false;

  *arena = (arena_t){ 0 };

  if (capacity == 0)
    return false;

  arena->buffer = malloc(capacity);
  if (!arena->buffer)
    return false;

  arena->capacity = capacity;
  return true;
}

void *arena_alloc_aligned(arena_t *arena, size_t alloc_size, size_t alignment) {
  if (!arena || !arena->buffer || arena->capacity == 0 || alloc_size == 0)
    return NULL;

  if (alignment == 0 || (alignment & (alignment - 1)) != 0)
    return NULL;

  uintptr_t current = (uintptr_t)(arena->buffer + arena->offset);
  uintptr_t aligned = (current + alignment - 1) & ~(alignment - 1);
  size_t padding = (size_t)(aligned - current);
  if (padding == alignment)
    padding = 0;
  if (padding > arena_remaining(arena))
    return NULL;

  size_t remaining = arena_remaining(arena) - padding;
  if (alloc_size > remaining)
    return NULL;

  size_t align_offset = arena->offset + padding;
  arena->offset = align_offset + alloc_size;
  return arena->buffer + align_offset;
}

void *arena_alloc(arena_t *arena, size_t alloc_size) {
  return arena_alloc_aligned(arena, alloc_size, _Alignof(max_align_t));
}

size_t arena_remaining(const arena_t *arena) {
  if (!arena)
    return 0;
  return arena->capacity - arena->offset;
}

void arena_reset(arena_t *arena) {
  if (!arena)
    return;
  arena->offset = 0;
}

void destroy_arena(arena_t *arena) {
  if (!arena)
    return;
  free(arena->buffer);
  arena->buffer = NULL;
  arena->offset = 0;
  arena->capacity = 0;
}
