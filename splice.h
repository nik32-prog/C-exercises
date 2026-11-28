#ifndef SPLICE
#include <stdio.h>
#define SPLICE 1

void wipe(void *array, int size) {
  for (int i = 0; i < size; i++) {
    *((long long int *)array + i) = 0;
  }
  return;
}

// i is the starting position, j is the ending position
int swap(void *str, int size, int i, int j) {
  if (i >= size || j >= size || i < 0 || j < 0) {
    printf("function: swap() in header file splice.h:\nfatal error:params i and j are not allowed indicies\n");
    return -1;
  }
  long long int tmp;
  tmp = *((long long int *)str + i * sizeof(long long int));
  
  *((long long int *)str + i) = *((long long int *)str + j);
  *((long long int *)str + i) = *((long long int *)tmp);
  return 0;
}

// size should be the char str[size] in initialization
// datasize should be the last index that contains useful data. if datasize is set to 0 (it does not matter to you)
// then size-1 will be used
int splice(void *str, int size, int datasize, int index, void *item) {
  if (datasize == 0) {
    datasize = size - 1;
  } else if (datasize >= size) {
    printf("function splice() in splice.h:\n\twarning: datasize is more or equal to size.\n\tsetting datasize = size - 1 ...\n");
    datasize = size - 1;
  }
  if (index < 0 || index >= size) {
    printf("function splice() in splice.h:\n\tfatal error: index is out of bounds\n\tterminating...\n");
    return -1;
  }
  if (index >= datasize) {
    printf("function splice() in splice.h: \n\twarning: index is out of data range\n\tsetting datasize to index + 1...\n");
    datasize = index + 1;
  }
  int val = 0;
  for (int i = 0; i < datasize - index; i++) {
    if (swap(str, size, datasize - i - 1, datasize - i) == -1) {
      printf("function splice() in splice.h:\n\tfatal error in function swap()\n\tterminating...\n");
      val = -1;
      break;
    }
  }
  if (val == -1) {
    return -1;
  }
  *((long long int *)str + index) = *((long long int *)item);
  return 0;
}

int del(void *str, int size, int datasize, int index) {
  if (datasize == 0) {
    datasize = size - 1;
  } else if (datasize >= size) {
    printf("function del() in splice.h:\n\twarning: datasize is more or equal to size.\n\tsetting datasize = size - 1 ...\n");
    datasize = size - 1;
  }
  if (index < 0 || index >= size) {
    printf("function del() in splice.h:\n\tfatal error: index is out of bounds\n\tterminating...\n");
    return -1;
  }
  if (index >= datasize) {
    printf("function del() in splice.h: \n\twarning: index is out of data range\n\tsetting datasize to index + 1...\n");
    datasize = index + 1;
  }
  for (int i = 0; i < datasize - index; i++) {
    *((long long int *)str + index + i) = *((long long int *)str + index + i + 1);
  }
  return 0;
}

#endif
