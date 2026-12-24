#ifndef DIAGCONFIGFILE_H
#define DIAGCONFIGFILE_H

typedef __SIZE_TYPE__ size_t;

struct FILE;

extern "C" {
size_t strlen(const char *text);
int strncmp(const char *a, const char *b, size_t size) __asm__("FUN_0804b0cc");
size_t fread(void *to, size_t size, size_t count, FILE *file) __asm__("FUN_0804b5d4");
}

int diagReadDigitSuffix(const char *name, const char *prefix, unsigned short base, unsigned short *value)
    __asm__("FUN_08fd41a0");
int diagReadLongs(unsigned **values, unsigned short *count, FILE *file) __asm__("FUN_08fd4250");
int diagReadShorts(unsigned short **values, unsigned short *count, FILE *file) __asm__("FUN_08fd42cc");
int diagReadLongs(int **values, unsigned short *count, FILE *file) __asm__("FUN_08fd42b8");
int diagReadShorts(short **values, unsigned short *count, FILE *file) __asm__("FUN_08fd4334");
int diagReadShort(unsigned short *value, FILE *file) __asm__("FUN_08fd43b4");
int diagReadString(char **text, FILE *file) __asm__("FUN_08fd4348");

#endif
