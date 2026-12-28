#include <stdio.h>

void stringRead(void)
{
  FILE *fp;
  char s[1024];
  int linecount = 0;

  fp = fopen("quoto.txt", "r");

  while (fgets(s, sizeof s, fp) != NULL)
    printf("%d: %s", ++linecount, s);

  fclose(fp);
}

int main(void)
{
    FILE *fp;                      // Variable to represent open file
    int c;

    fp = fopen("hello.txt", "r");  // Open file for reading
    
    while ((c = fgetc(fp)) != EOF)
        printf("%c", c);

    fclose(fp);                    // Close the file when done
    
    stringRead();
}
