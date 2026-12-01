#ifndef HG_H
#define HG_H

extern void *hgAlloc(void *ctx, int size, int a, int b, int c);
extern void hgFree(void *ctx, void *p);
extern void *hgTempAlloc(void *ctx, int size);
extern void hgTempFree(void *ctx, void *p);
extern void hgOutOfMemory(void *ctx);
extern void hgError(void *ctx, int code, const char *msg);
extern void *hgAllocChecked(void *ctx, int size, int a, int b, int c);
extern void *hgRealloc(void *ctx, void *p, int size);

typedef struct HGError {
    int code;
    char msg[128];
} HGError;

int hgErrorInit(HGError *e);
int hgErrorSet(HGError *e, int code, const char *msg);
int hgErrorReport(HGError *e, void *ctx);

unsigned hgStrLen(const char *s);
void hgStrCpy(char *d, const char *s);
char *hgStrDup(const char *s, void *ctx);
int hgStrAppend(char **ps, const char *s, void *ctx);
char *hgStrConcat(const char *a, const char *b, void *ctx);
int hgStrEndsWith(const char *s, const char *suffix);

extern int hgRef(void *owner, void *obj) __asm__("FUN_0001da18");
extern int hgUnref(void *owner, void *obj) __asm__("FUN_0001da80");
extern float hgByteToUnit(unsigned char b);

extern void hgLog(int level, const char *msg, ...);

typedef union HGFloat {
    int i;
    float f;
} HGFloat;

extern int hgSin(int x) __asm__("FUN_00042b24");
extern int hgCos(int x) __asm__("FUN_00042b7c");

float hgByteToFloat(int b);

#endif
