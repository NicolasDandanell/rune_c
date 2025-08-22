#ifndef STRING_H
#define STRING_H

#include <stdint.h>
#include <stddef.h>

void* memcpy(void* dest, const void* src, unsigned int size);
void* memset(void* dest, const int value, unsigned int size);

#endif // STRING_H
