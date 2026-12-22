#ifndef LIBCIMPORTS_H
#define LIBCIMPORTS_H

extern "C" {
void *memset(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
void *memcpy(void *to, const void *from, unsigned size) __asm__("FUN_08049910");
unsigned strlen(const char *s) __asm__("FUN_0804cc08");
char *strcpy(char *to, const char *from) __asm__("FUN_08048cd0");
int strcmp(const char *a, const char *b) __asm__("FUN_0804bcd4");
int stricmp(const char *a, const char *b) __asm__("FUN_0804a764");
char *getenv(const char *name) __asm__("FUN_08049494");
int close(int fd) __asm__("FUN_0804d12c");
int fflush(void *file) __asm__("FUN_0804a02c");
int fclose(void *file) __asm__("FUN_0804b98c");
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

#endif
