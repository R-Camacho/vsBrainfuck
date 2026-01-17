#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAPE_SIZE 1024

static unsigned char array[TAPE_SIZE] = {0};
static int ptr;
static char *program;

void interpret_token() {

  switch (*program) {
  case '>':
    ptr = (ptr + 1 + TAPE_SIZE) % TAPE_SIZE;
    program++;
    return;
  case '<':
    ptr = (ptr - 1 + TAPE_SIZE) % TAPE_SIZE;
    program++;
    return;
  case '+':
    array[ptr]++;
    program++;
    return;
  case '-':
    array[ptr]--;
    program++;
    return;
  case '.':
    putchar(array[ptr]);
    program++;
    return;
  case ',':
    array[ptr] = getchar();
    program++;
    return;
  case '[': {

    if (array[ptr] == 0) {
      // "Comment loop". Check hello.b for example.

      int count = 1; // Number of '[' seen. (There may be brackets inside comments)
      while (count > 0) {
        program++;
        if (*program == '[') {
            count++;
        } else if (*program == ']') {
            count--;
        }
      }
    } else {
      char *saved = program;
      while (array[ptr] != 0) {
        program = saved;
        program++;
        while (*program != ']') {
          interpret_token();
        }
      }
    }
    program++;
    return;
  }
  case ']':
    program++;
    return;
  default:
    program++;
    return;
  }
}

int main(int argc, char *argv[]) {

  if (argc != 2) {
      puts("Please pass the filepath as an argument.");
      return 1;
  }

  FILE *file = fopen(argv[1], "r");
  if (!file)
    return 1;

  fseek(file, 0, SEEK_END);
  size_t program_size = ftell(file);
  rewind(file);

  char *start = calloc(program_size + 1, sizeof(char));
  program = start;
  fread(program, sizeof(char), program_size, file);
  fclose(file);

  ptr = 0;
  while (*program) {
    interpret_token();
  }

  free(start);
  return 0;
}
