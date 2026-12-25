#include "utils/string.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

string_view_t string_view_from_cstr(const char *cstr) {
  return (string_view_t){
    .data = cstr,
    .size = strlen(cstr)
  };
}

string_view_t string_view_from_parts(const char *data, size_t size) {
  return (string_view_t){
    .data = data,
    .size = size
  };
}

string_view_t string_view_from_empty() {
  return (string_view_t){
    .data = "",
    .size = 0
  };
}

size_t string_view_size(string_view_t string_view) {
  return string_view.size;
}

bool string_view_empty(string_view_t string_view) {
  return string_view.size == 0;
}

const char *string_view_data(string_view_t string_view) {
  return string_view.data;
}

char string_view_at(string_view_t string_view, size_t position) {
  if (position >= string_view.size)
    return '\0';
  return string_view_at_unchecked(string_view, position);
}

char string_view_at_unchecked(string_view_t string_view, size_t position) {
  return string_view.data[position];
}

int string_view_compare(string_view_t lhs, string_view_t rhs) {
  size_t min_length = lhs.size < rhs.size ? lhs.size : rhs.size;
  int result = memcmp(lhs.data, rhs.data, min_length);

  if (result != 0)
    return result;
  if (lhs.size < rhs.size)
    return -1;
  if (lhs.size > rhs.size)
    return 1;
  return 0;
}

bool string_view_equals(string_view_t lhs, string_view_t rhs) {
  return string_view_compare(lhs, rhs) == 0;
}

bool string_view_starts_with(string_view_t string_view, string_view_t prefix) {
  if (prefix.size > string_view.size)
    return false;
  string_view_t paritial_view = string_view_substr(string_view, 0, prefix.size);
  return string_view_equals(paritial_view, prefix);
}

bool string_view_ends_with(string_view_t string_view, string_view_t suffix) {
  if (suffix.size > string_view.size)
    return false;
  string_view_t partial_view = string_view_substr(string_view, string_view.size - suffix.size, suffix.size);
  return string_view_equals(partial_view, suffix);
}

size_t string_view_find(string_view_t string_view, string_view_t needle) {
  if (needle.size > string_view.size)
    return SIZE_MAX;
  if (needle.size == 0)
    return 0;

  size_t last_index = string_view.size - needle.size;
  for (size_t i = 0; i <= last_index; i++) {
    string_view_t candidate = string_view_substr(string_view, i, needle.size);
    if (string_view_equals(candidate, needle))
      return i;
  }
  return SIZE_MAX;
}

size_t string_view_find_char(string_view_t string_view, char character) {
  for (size_t i = 0; i < string_view.size; i++) {
    if (string_view.data[i] == character)
      return i;
  }
  return SIZE_MAX;
}

string_view_t string_view_substr(string_view_t string_view, size_t position, size_t count) {
  if (position + count > string_view.size)
    return string_view_from_empty();
  return string_view_from_parts(string_view.data + position, count);
}

string_view_t string_view_trim(string_view_t string_view) {
  size_t start = 0;
  while (start < string_view.size && isspace((unsigned char)string_view.data[start])) {
    start++;
  }

  size_t end = string_view.size - 1;
  while (end > start && isspace((unsigned char)string_view.data[end])) {
    end--;
  }

  return string_view_substr(string_view, start, end - start);
}

string_view_t string_view_trim_start(string_view_t string_view) {
  size_t start = 0;
  while (start < string_view.size && isspace((unsigned char)string_view.data[start])) {
    start++;
  }
  return string_view_substr(string_view, start, string_view.size - start);
}

string_view_t string_view_trim_end(string_view_t string_view) {
  size_t end = string_view.size - 1;
  while (end > 0 && isspace((unsigned char)string_view.data[end])) {
    end--;
  }
  return string_view_substr(string_view, 0, end);
}

bool string_view_to_cstr(string_view_t string_view, char *buffer, size_t capacity) {
  if (capacity <= string_view.size)
    return false;
  memcpy(buffer, string_view.data, string_view.size);
  buffer[string_view.size] = '\0';
  return true;
}

void string_view_print(string_view_t string_view) {
  fwrite(string_view.data, 1, string_view.size, stdout);
}

void string_view_println(string_view_t string_view) {
  string_view_print(string_view);
  putchar('\n');
}
