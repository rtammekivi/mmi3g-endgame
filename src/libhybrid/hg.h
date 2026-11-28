#ifndef HG_H
#define HG_H

extern void *hgAlloc(void *ctx, int size, int a, int b, int c) __asm__("FUN_0001cb88");
extern void hgFree(void *ctx, void *p) __asm__("FUN_0001cc04");
extern void hgLog(int level, const char *msg) __asm__("FUN_0001d434");

extern float hgByteToFloat(int b) __asm__("FUN_0001c700");

#endif
