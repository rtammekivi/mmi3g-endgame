#ifndef LWTTRACING_H
#define LWTTRACING_H

void lwtTrace(void *trace, const char *format, ...) __asm__("FUN_08f0c568");
int navPrint(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");

extern char lwtTraceInfo[] __asm__("d_09d5e734");

#endif
