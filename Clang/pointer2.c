#include <stdio.h>
#include <string.h>

int main(void)
{
  char s[] = "Goats!";
  char t[100];

  memcpy(t, s, 7);

  int a[5] = {11, 22, 33, 44, 55};

  int *p = &a[0];  // Or "int *p = a;" works just as well

  for (int i = 0; i < 5; i++) {
      printf("%d\n", *(p + i));  // Same as p[i]!
  }
}
