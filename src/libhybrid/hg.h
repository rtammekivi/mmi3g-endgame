#ifndef HG_H
#define HG_H

extern void *hgAlloc(void *ctx, int size, int a, int b, int c) __asm__("FUN_0001cb88");
extern void hgFree(void *ctx, void *p) __asm__("FUN_0001cc04");
extern void *hgTempAlloc(void *ctx, int size) __asm__("FUN_0001cc5c");
extern void hgTempFree(void *ctx, void *p) __asm__("FUN_0001cc88");
extern void hgOutOfMemory(void *ctx) __asm__("FUN_0001cd7c");
extern void hgError(void *ctx, int code, const char *msg) __asm__("FUN_0001cda8");
extern void *hgAllocChecked(void *ctx, int size, int a, int b, int c) __asm__("FUN_0001cbb8");
extern void *hgRealloc(void *ctx, void *p, int size) __asm__("FUN_0001cc30");

typedef struct HGError {
    int code;
    char msg[128];
} HGError;

extern int hgErrorInit(HGError *e) __asm__("FUN_00019b98");
extern int hgErrorSet(HGError *e, int code, const char *msg) __asm__("FUN_00019bb0");
extern int hgErrorReport(HGError *e, void *ctx) __asm__("FUN_00019be4");

extern unsigned hgStrLen(const char *s) __asm__("FUN_0001c338");
extern void hgStrCpy(char *d, const char *s) __asm__("FUN_0001c354");
extern char *hgStrDup(const char *s, void *ctx) __asm__("FUN_0001c2e0");
extern int hgStrAppend(char **ps, const char *s, void *ctx) __asm__("FUN_0001c37c");
extern char *hgStrConcat(const char *a, const char *b, void *ctx) __asm__("FUN_0001c420");
extern int hgStrEndsWith(const char *s, const char *suffix) __asm__("FUN_0001c4d8");

extern int hgRef(void *owner, void *obj) __asm__("FUN_0001da18");
extern int hgUnref(void *owner, void *obj) __asm__("FUN_0001da80");
extern float hgByteToUnit(unsigned char b);

extern void hgLog(int level, const char *msg) __asm__("FUN_0001d434");

typedef union HGFloat {
    int i;
    float f;
} HGFloat;

extern int hgSin(int x) __asm__("FUN_00042b24");
extern int hgCos(int x) __asm__("FUN_00042b7c");

extern float hgByteToFloat(int b) __asm__("FUN_0001c700");

#endif
