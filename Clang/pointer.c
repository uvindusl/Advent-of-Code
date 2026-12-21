#include <stdio.h>

int increament(int *p)
{
  *p = *p + 1;
}

int main(void)
{

  int i = 10;
  int *j = &i; // now int* j has address of i

  printf("i variable value %d\n", i);
  printf("j poninter variable value %d\n", *j);

  increament(j);

  printf("i variable value %d\n", i);
}
