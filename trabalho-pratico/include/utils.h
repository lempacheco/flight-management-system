#ifndef UTILS_H
#define UTILS_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "aeroportos.h"

int string2Int(const char* str, int N);
char* int2String(int i, int N);

#define MAX_LINE_LENGTH 16384  // 16KB which means 16 * 1024
#define MAX_TOKENS 12

#endif
