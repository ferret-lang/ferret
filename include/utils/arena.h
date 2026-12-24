#ifndef FCL_ARENA_H
#define FCL_ARENA_H

#include <stdbool.h>
#include <stddef.h>

typedef struct arena_t {
  char *buffer;
  size_t offset;
  size_t capacity;
} arena_t;

/**
 * Initialize an arena with the given capacity.
 * On failure the arena is left empty and safe to destroy.
 */
bool init_arena(arena_t *arena, size_t capacity);

/**
 * Allocate memory from the arena with the specified alignment.
 * Returns a pointer to the allocated memory,
 * or NULL if the allocation fails.
 */
void *arena_alloc_aligned(arena_t *arena, size_t size, size_t alignment);

/**
 * Allocate memory from the arena with default alignment.
 */
void *arena_alloc(arena_t *arena, size_t size);

/**
 * Return the remaining capacity of the arena.
 */
size_t arena_remaining(const arena_t *arena);

/**
 * Reset the arena, making all the previously allocated
 * memory available for reuse. This does not free the memory,
 * but simply resets the offset to the beginning of the buffer.
 */
void arena_reset(arena_t *arena);

/**
 * Destroy the arena and free its resources.
 */
void destroy_arena(arena_t *arena);

#endif
