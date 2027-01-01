#include <stdio.h>
#include <string.h>

#define MAXC 1000

int main(void)
{
  char input[MAXC] = "";

  while (1) {
    printf("tiny bash > ");
    if (fgets(input, MAXC, stdin)) {
      if (*input == '\n') {
        continue;
      }
      size_t len = strlen(input);
      if (len && input[len-1] == '\n')
        input[--len] = 0;
      printf("tiny bash > %s\n", input);
    }
    else {
      // when got EOF exits the the loop
      fprintf(stderr, "EOF --bye.\n");
      break;
    }
  }


  return 0;
}
