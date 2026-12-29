#include <stdio.h>

int main(void)
{
  FILE *fp;
  int c;
  int array[1999] = {0};
  int number;
  int i = 0;
  int common_id[4] = {0};
  int count_arry[4] = {0};
  int count = 1;
  int index = 0;

  // open the text file in read mode.
  fp = fopen("numbers.txt", "r");
  if (fp == NULL) {
    printf("File not found\n");
    return 1;
  }

  // while loop thorugh the file and get the number and add it to the array.
  while (fscanf(fp, "%d", &number) != EOF) {
    // printf("Number = %d\n",number);
    array[i] = number; 
    i ++;
  }

  // print array to verify whether numbers are succesfully store in to array.
  // for (int i = 0; i < 1999; i++)
  //   printf("%d\n", array[i]);

  fclose(fp);

  // loop thorugh the number list
  for (int i = 0; i < sizeof(array) / sizeof(int); i++){
    // store a number in varibale to compare
    int number1 = array[i];
    // get a count
    count = 1;
    // if number is zero skip that
    if (number1 == 0) continue;

    for (int j = i; j < sizeof(array) / sizeof(int); j++){
      if (number1 == array[j]){
        // printf("number %d count %d\n", number1, count);
        count++;
        // to make the number not repeat again. apply zero to that number
        array[j] = 0;
      }

    }

    if (index == 0){
      common_id[index] = number1;
      count_arry[index] = count;
      index++;
    } else if (count_arry[0] > count){
      if (count_arry[1] < count) {
        count_arry[1] = count_arry[1];
        common_id[2] = common_id[1];
        count_arry[1] = count;
        common_id[1] = number1;
      } else if (count_arry[2] < count) {
        count_arry[2] = count;
        common_id[2] = number1;
      } else {
        continue;
      }
    } else if (count_arry[0] < count){
      count_arry[2] = count_arry[1];
      common_id[2] = common_id[1];
      count_arry[1] = count_arry[0];
      common_id[1] = common_id[0];
      count_arry[0] = count;
      common_id[0] = number1;
    }

  }

  for (int i = 0; i < 3; i++)
    printf("%d\n", common_id[i]);

  int final = common_id[0] * common_id[1] * common_id[2];
  printf("Final Answer %d\n", final);
  
  return 0;
}
