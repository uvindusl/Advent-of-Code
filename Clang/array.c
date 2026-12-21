#include <stdio.h>

// try to create the length of that return length of the array
// but when the array pass to function as a parameter it will
// call as a pointer int *x
// ! need to figure it out later
int lengthof(int x[]) {
  return sizeof x / sizeof(int);
}

int main(void)
{
  int x[12];

  int z = lengthof(x);

  printf("%d\n", z);
}
