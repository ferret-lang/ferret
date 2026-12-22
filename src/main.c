#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Error: expected exactly one argument\n");
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *file = fopen(argv[1], "rb");
  if (file == NULL) {
    fprintf(stderr, "Error: could not open '%s'\n", argv[1]);
    perror("Error");
    return EXIT_FAILURE;
  }

  int c;
  while ((c = fgetc(file)) != EOF) {
    if (putchar(c) == EOF) {
      fprintf(stderr, "Error: failed to write to stdout\n");
      fclose(file);
      return EXIT_FAILURE;
    }
  }
  if (ferror(file)) {
    fprintf(stderr, "Error: failed to read '%s'\n", argv[1]);
    perror("Error");
    fclose(file);
    return EXIT_FAILURE;
  }

  if (fclose(file) == EOF) {
    fprintf(stderr, "Error: failed to close file\n");
    perror("Error");
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
