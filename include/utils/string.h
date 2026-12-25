#ifndef FLC_STRING_H
#define FLC_STRING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define STRING_VIEW_NPOS SIZE_MAX

typedef struct string_view_t {
  const char *data;
  size_t size;
} string_view_t;

// Creates a non-owning string view from a null-terminated C string.
string_view_t string_view_from_cstr(const char *cstr);
// Creates a non-owning string view from a character pointer and a size.
string_view_t string_view_from_parts(const char *data, size_t size);
// Creates an empty string view.
string_view_t string_view_from_empty(void);

// Returns the size of the string view.
size_t string_view_size(string_view_t string_view);
// Returns true if the string view is empty, false otherwise.
bool string_view_empty(string_view_t string_view);
// Returns a pointer to the data of the string view.
const char *string_view_data(string_view_t string_view);

// Returns the character at the specified position in the string view.
char string_view_at(string_view_t string_view, size_t position);
// Returns the character at the specified position without bounds checking.
char string_view_at_unchecked(string_view_t string_view, size_t position);

// Compares two string views lexicographically.
int string_view_compare(string_view_t lhs, string_view_t rhs);
// Checks if two string views are equal.
bool string_view_equals(string_view_t lhs, string_view_t rhs);
// Checks if the string view starts with the specified prefix.
bool string_view_starts_with(string_view_t string_view, string_view_t prefix);
// Checks if the string view ends with the specified suffix.
bool string_view_ends_with(string_view_t string_view, string_view_t suffix);

// Returns the index of the first occurrence of the needle in the string view.
size_t string_view_find(string_view_t string_view, string_view_t needle);
// Returns the index of the first occurrence of the character in the string view.
size_t string_view_find_char(string_view_t string_view, char character);

// Returns a substring of the string view starting at the specified position,
// and with the specified count of characters with bounds checking.
string_view_t string_view_subview(string_view_t string_view, size_t position, size_t count);

// Trim whitespace characters from the beginning and end of the string view.
string_view_t string_view_trim(string_view_t string_view);
// Trim whitespace characters from the beginning of the string view.
string_view_t string_view_trim_start(string_view_t string_view);
// Trim whitespace characters from the end of the string view.
string_view_t string_view_trim_end(string_view_t string_view);

// Converts a string view to a null-terminated C string.
// Capacity is the size of the buffer, including space for the null terminator.
bool string_view_to_cstr(string_view_t string_view, char *buffer, size_t capacity);

// Prints the string view to the standard output.
void string_view_print(string_view_t string_view);
// Prints the string view to the standard output followed by a newline.
void string_view_println(string_view_t string_view);

#endif
