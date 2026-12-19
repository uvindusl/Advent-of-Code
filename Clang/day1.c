#include <stdio.h>

int main(void)
{

  // open a file 
  FILE *fp;
  fp = fopen("day1.txt" , "r");
  int c = fgetc(fp);
  printf("%c\n", c);


  printf("Hello World!");
}
