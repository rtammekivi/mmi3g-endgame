#ifndef _STDLIB_H_INCLUDED
#define _STDLIB_H_INCLUDED

#include <sys/platform.h>

void *malloc(unsigned int size);
void free(void *ptr);
long strtol(const char *s, char **end, int base);

#endif
