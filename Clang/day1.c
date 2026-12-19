#include <stdio.h>

int main(void)
{

  // open a file 
  FILE *fp;
  fp = fopen("day1.txt" , "r");

  // if not file return 1 with error msg
  if (fp == NULL)
  {
    printf("No file found\n");
    return 1;
  }

  // read and print first char
  int c = fgetc(fp);
  printf("%c\n", c);
}
