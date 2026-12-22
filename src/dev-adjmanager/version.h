#ifndef VERSION_H
#define VERSION_H

#include <stddef.h>

const char *versionGet(const char *key) __asm__("FUN_080469a0");
char *versionString(char *buf, size_t size) __asm__("FUN_08046a60");

#endif
