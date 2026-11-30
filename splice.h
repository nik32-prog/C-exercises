#ifndef SPLICE
#include <stdio.h>
#define SPLICE 1

void wipe(void *array, int size);

// i is the starting position, j is the ending position
int swap(void *str, int size, int i, int j);

// size should be the char str[size] in initialization
// datasize should be the last index that contains useful data. if datasize is set to 0 (it does not matter to you)
// then size-1 will be used
int splice(void *str, int size, int datasize, int index, void *item);

int del(void *str, int size, int datasize, int index);

#endif
