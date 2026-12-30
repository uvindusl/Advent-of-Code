#include <stdio.h>

int main(void)
{
  FILE *fp;
  int c;
  char s[1000];
  int y = 0;
  char color[6] = "roygbv";
  int count = 0;
  int distance = 0;
  int index = 0;

  // open the input file and error handling.
  fp = fopen("program.txt", "r");
  if (fp == NULL) {
    printf("File is Not found\n");
    return 1;
  }

  // get robot program to the string.
  while ((c = fgetc(fp)) != EOF){
    if (c == '\n') continue;
    s[y] = c;
    y++;
  }

  // print the string to verify.
  // printf("%s", s);

  // close the open file.
  fclose(fp);

  int x = 0;
  while (x < y){
    printf("starting point %c -> the %c\n", color[index], s[x]);
    while (1) {
      index++;
      if (index == 6) index = 0;
      count++;
      if(s[x] == color[index]){
        printf("Found %c and count = %d\n", s[x], count);
        // make index to go the required starting point
        // index++;
        // if (index == 6) index = 0;
        distance += count;
        count = 0;
        break;
        // if the correct number found array need to break
      }
      // else {
      //   count++;
      //   printf("s item %c current item %c\n", s[x], color[i]);
      //   printf("count %d\n", count);
      // }
    }
    x++;
  }

  printf("Distance %d", distance);
}
