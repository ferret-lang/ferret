#ifndef FCL_ARENA_H
#define FCL_ARENA_H

#include <stdbool.h>
#include <stddef.h>

typedef struct arena_t {
  char *buffer;
  size_t offset;
  size_t capacity;
} arena_t;

// Initialize an arena with the given capacity.
bool arena_init(arena_t *arena, size_t capacity);
// Destroy the arena and free its resources.
void destroy_arena(arena_t *arena);

// Reset the arena to its initial state,
// making all previously allocated memory available for reuse.
void arena_reset(arena_t *arena);

// Return the remaining capacity of the arena.
size_t arena_remaining(const arena_t *arena);

// Allocate memory from the arena with the specified alignment.
void *arena_alloc_aligned(arena_t *arena, size_t size, size_t alignment);
// Allocate memory from the arena with _Alignof(max_align_t).
void *arena_alloc(arena_t *arena, size_t size);

#endif
