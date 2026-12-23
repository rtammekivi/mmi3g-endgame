#ifndef KPRINTF_H
#define KPRINTF_H

#include <stdarg.h>

int kvsnprintf(char *buf, unsigned buflen, const char *fmt, va_list ap);
int ksprintf(char *buffer, const char *fmt, ...);
int kprintf(const char *fmt, ...);
void kprintf_init(void);

#endif
