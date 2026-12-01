#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "hgj.h"

typedef struct HGJContext {
    struct HGJContext *self;
    int unk04;
    void *mutex;
    void *lock;
    int owner;
    int depth;
    int refs;
    void *mem;
    int callbacks;
    int code;
    char *msg;
    int msgLen;
    int details;
    void *cmds[32];
    unsigned numCmds;
    unsigned readPos;
    unsigned cmdEnd;
    unsigned mark;
    int unkc4;
    int unkc8;
} HGJContext;

typedef struct HGJProxy {
    HGJContext *ctx;
    void (*destroy)(struct HGJProxy *p);
} HGJProxy;

typedef struct HGJMemFrame {
    int a;
    int b;
} HGJMemFrame;

extern void *hgMemCreate(int size) __asm__("FUN_0001d508");
extern void hgMemDestroy(void *m) __asm__("FUN_0001d5cc");
extern void *hgMemAlloc(void *m, int size, const char *tag, const char *file, int line) __asm__("FUN_0001d680");
extern void hgMemFree(void *m, void *p) __asm__("FUN_0001d6c8");
extern void *hgMemRealloc(void *m, void *p, int size) __asm__("FUN_0001d6f8");
extern void *hgMemTempAlloc(void *m, int size) __asm__("FUN_0001d758");
extern void hgMemTempFree(void *m, void *p) __asm__("FUN_0001d7e8");
extern int hgMemSetFailPattern(void *m, jint *v, int n) __asm__("FUN_0001d838");
extern void hgMemPush(void *m, HGJMemFrame *f) __asm__("FUN_0001d8d4");
extern void hgMemPop(void *m, HGJMemFrame *f) __asm__("FUN_0001d8e8");
extern char *hgjStringDecode(int enc, int arg, const char *s, const char *e, const char **end, void *ctx)
    __asm__("FUN_0001e680");
extern void *hgNullMutexCreate(void);
extern void hgNullMutexDestroy(void *m);
extern void hgNullMutexLock(void *m);
extern void hgNullMutexUnlock(void *m);
extern int hgSysNull(void);
extern void hgPrint(const char *msg);
extern void hgPrintError(const char *msg);
extern void hgPrintWarning(const char *msg);
extern int hgjArrayLength(HGJArray *a);
extern jint *hgjArrayInts(HGJArray *a, int i, int n);
extern jbyte *hgjArrayBytesRW(HGJArray *a, int i, int n);
extern jint *hgjArrayIntsRW(HGJArray *a, int i, int n);
extern void hgjArrayRelease(HGJArray *a);

void hgFree(HGJContext *c, void *p);
void hgContextLock(HGJContext *c);
void hgContextUnlock(HGJContext *c);
void hgClearError(HGJContext *c);

HGJContext *hgContextCreate(void)
{
    void *mem = hgMemCreate(16834);
    HGJContext *c;

    if (mem == 0)
        return 0;
    c = hgMemAlloc(mem, sizeof(HGJContext), "HGJContext", "../../../../libs/hgjava/src/c/core/hgjContext.c", 90);
    if (c == 0) {
        hgMemDestroy(mem);
        return 0;
    }
    c->self = c;
    c->unk04 = 0;
    c->mutex = 0;
    c->lock = 0;
    c->owner = 0;
    c->depth = 0;
    c->refs = 1;
    c->mem = mem;
    c->callbacks = 0;
    c->code = 0;
    c->details = 0;
    c->msg = 0;
    c->msgLen = 0;
    c->numCmds = 0;
    c->cmdEnd = 0;
    c->readPos = 0;
    c->mark = -1;
    c->unkc4 = 0;
    c->mutex = hgNullMutexCreate();
    if (c->mutex != 0)
        c->lock = hgNullMutexCreate();
    if (c->lock == 0) {
        if (c->mutex != 0)
            hgNullMutexDestroy(c->mutex);
        hgMemFree(mem, c);
        hgMemDestroy(mem);
        return 0;
    }
    memset(c->cmds, 0, sizeof(c->cmds));
    return c;
}

void hgContextRetain(HGJContext *c)
{
    hgNullMutexLock(c->mutex);
    c->refs++;
    hgNullMutexUnlock(c->mutex);
}

void hgContextRelease(HGJContext *c)
{
    void *mem;

    hgNullMutexLock(c->mutex);
    if (--c->refs != 0) {
        hgNullMutexUnlock(c->mutex);
        return;
    }
    hgFree(c, c->msg);
    while (c->numCmds != 0)
        hgFree(c, c->cmds[--c->numCmds]);
    hgNullMutexDestroy(c->mutex);
    hgNullMutexDestroy(c->lock);
    mem = c->mem;
    hgMemFree(mem, c);
    hgMemDestroy(mem);
}

int hgVersion(void)
{
    return -1;
}

void hgContextLock(HGJContext *c)
{
    int self = hgSysNull();

    hgNullMutexLock(c->mutex);
    if (c->depth == 0 || c->owner != self) {
        hgNullMutexUnlock(c->mutex);
        hgNullMutexLock(c->lock);
        hgNullMutexLock(c->mutex);
    }
    c->owner = self;
    c->depth++;
    hgNullMutexUnlock(c->mutex);
}

void hgContextUnlock(HGJContext *c)
{
    if (--c->depth == 0)
        hgNullMutexUnlock(c->lock);
}

void hgjLock(void *ctx)
{
    hgContextLock(ctx);
    hgClearError(ctx);
}

void hgjUnlock(void *ctx)
{
    hgContextUnlock(ctx);
}

void hgNativeProxyFinalize(HGJProxy *p)
{
    HGJContext *c = p->ctx;
    HGJMemFrame f;

    hgContextLock(c);
    c->callbacks++;
    hgMemPush(c->mem, &f);
    if (p->destroy != 0)
        p->destroy(p);
    hgMemPop(c->mem, &f);
    c->callbacks--;
    hgContextUnlock(c);
    hgContextRelease(c);
}

void *hgAlloc(HGJContext *c, int size, const char *tag, const char *file, int line)
{
    return hgMemAlloc(c->mem, size, tag, file, line);
}

void hgOutOfMemory(HGJContext *c);

void *hgAllocChecked(HGJContext *c, int size, const char *tag, const char *file, int line)
{
    void *p = hgMemAlloc(c->mem, size, tag, file, line);

    if (p == 0) {
        hgOutOfMemory(c);
        return 0;
    }
    return p;
}

void hgFree(HGJContext *c, void *p)
{
    hgMemFree(c->mem, p);
}

void *hgRealloc(HGJContext *c, void *p, int size)
{
    return hgMemRealloc(c->mem, p, size);
}

void *hgTempAlloc(HGJContext *c, int size)
{
    return hgMemTempAlloc(c->mem, size);
}

void hgTempFree(HGJContext *c, void *p)
{
    hgMemTempFree(c->mem, p);
}

int hgSetMallocFailPattern(HGJContext *c, HGJArray *a)
{
    int ok = 1;
    jint *v;
    int n;

    hgContextLock(c);
    hgMemSetFailPattern(c->mem, 0, 0);
    if (a != 0) {
        n = hgjArrayLength(a);
        if (n > 0) {
            v = hgjArrayInts(a, 0, n);
            if (v == 0)
                ok = 0;
            else {
                ok = hgMemSetFailPattern(c->mem, v, 0);
                hgjArrayRelease(a);
            }
        }
    }
    hgContextUnlock(c);
    return ok;
}

int hgSetError(HGJContext *c, int code)
{
    if (c->callbacks != 0)
        return 0;
    if (c->code != 0)
        return 0;
    c->code = code;
    c->unkc4 = 1;
    return 1;
}

void hgOutOfMemory(HGJContext *c)
{
    hgSetError(c, 3);
}

void hgError(HGJContext *c, int code, const char *msg)
{
    const char *end;

    if (hgSetError(c, code) && msg != 0) {
        c->msg = hgjStringDecode(0, 3, msg, 0, &end, c);
        c->msgLen = end - c->msg;
    }
}

void hgClearError(HGJContext *c)
{
    if (c->callbacks == 0) {
        c->code = 0;
        if (c->msg != 0) {
            hgFree(c, c->msg);
            c->msg = 0;
            c->msgLen = 0;
        }
        c->details = 0;
    }
}

int hgHasError(HGJContext *c)
{
    return c->callbacks == 0 && c->code != 0;
}

int hgGetExceptionType(HGJContext *c)
{
    return c->code;
}

static __inline__ int hgMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

jboolean hgGetExceptionMessage(HGJContext *c, HGJArray *a)
{
    jbyte *p;
    int n;

    if (a == 0)
        return 1;
    hgContextLock(c);
    n = hgMin(hgjArrayLength(a), c->msgLen);
    p = hgjArrayBytesRW(a, 0, n);
    if (p == 0) {
        hgContextUnlock(c);
        return 0;
    }
    memcpy(p, c->msg, n);
    hgjArrayRelease(a);
    hgContextUnlock(c);
    return 1;
}

int hgGetExceptionMessageSize(HGJContext *c)
{
    return c->msgLen;
}

int hgGetExceptionDetails(HGJContext *c)
{
    return c->details;
}

int hgCmdSize(int op)
{
    static const int sizes[] = { 1, 2, 3, 3, 3, 2 };

    return sizes[op & 15];
}

int hgAppendCmds(HGJContext *c, const int *data)
{
    int n = hgCmdSize(*data);
    const int *src;
    unsigned chunk;
    unsigned off;
    int *dst;
    int left;
    int k;

    if (c->callbacks != 0)
        return 0;
    while (n + c->cmdEnd > c->numCmds << 12) {
        if (c->numCmds == 32)
            return 0;
        if ((c->cmds[c->numCmds] = hgAlloc(c, 16384, 0, 0, 0)) == 0)
            return 0;
        c->numCmds++;
    }
    src = data;
    left = n;
    chunk = c->cmdEnd >> 12;
    off = c->cmdEnd & 4095;
    dst = (int *)c->cmds[chunk] + off;
    k = hgMin(left, 4096 - off);
    while (left != 0) {
        memcpy(dst, src, k * 4);
        src += k;
        left -= k;
        k = hgMin(left, 4096);
        chunk++;
        dst = c->cmds[chunk];
    }
    c->cmdEnd += n;
    return 1;
}

int hgReplaceCmds(HGJContext *c, const int *data, const int *repl)
{
    unsigned left;
    unsigned chunk;
    unsigned off;
    int match;
    int n;
    int i;

    if (c->callbacks != 0)
        return 0;
    left = c->cmdEnd - c->readPos;
    chunk = c->readPos >> 12;
    off = c->readPos & 4095;
    while (left != 0) {
        n = hgCmdSize(((int *)c->cmds[chunk])[off]);
        match = 1;
        for (i = 0; i < n; i++) {
            if (match && ((int *)c->cmds[chunk])[off] != data[i])
                match = 0;
            off++;
            if (off == 4096) {
                chunk++;
                off = 0;
            }
        }
        if (match) {
            for (i = n - 1; i >= 0; i--) {
                if (off == 0) {
                    chunk--;
                    off = 4096;
                }
                off--;
                ((int *)c->cmds[chunk])[off] = repl[i];
            }
            return 1;
        }
        left -= n;
    }
    return 0;
}

int hgCanFetchCmds(HGJContext *c)
{
    return c->readPos < c->cmdEnd || c->unkc4 != 0;
}

void hgResetCmds(HGJContext *c)
{
    while (c->numCmds > 1)
        hgFree(c, c->cmds[--c->numCmds]);
    c->readPos = 0;
    c->cmdEnd = 0;
    c->mark = -1;
    c->unkc4 = 0;
}

int hgFetchCmds(HGJContext *c, HGJArray *a, int off, int n)
{
    int got = 0;
    jint *dst;
    const int *src;
    unsigned chunk;
    unsigned pos;
    int left;
    int k;

    if (a == 0)
        return -1;
    if (hgjArrayLength(a) < off + n)
        return 0;
    hgContextLock(c);
    dst = hgjArrayIntsRW(a, off, n);
    if (dst == 0) {
        hgContextUnlock(c);
        return -1;
    }
    left = hgMin(c->cmdEnd - c->readPos, n);
    chunk = c->readPos >> 12;
    pos = c->readPos & 4095;
    src = (int *)c->cmds[chunk] + pos;
    k = hgMin(left, 4096 - pos);
    while (left != 0) {
        memcpy(dst, src, k * 4);
        dst += k;
        left -= k;
        got += k;
        k = hgMin(left, 4096);
        chunk++;
        src = c->cmds[chunk];
    }
    c->readPos += got;
    if (got < n && c->unkc4 != 0) {
        *dst = 0;
        got++;
        c->unkc4 = 0;
    }
    if (!hgCanFetchCmds(c))
        hgResetCmds(c);
    hgjArrayRelease(a);
    hgContextUnlock(c);
    return got;
}

void hgCmdMark(HGJContext *c)
{
    c->mark = c->cmdEnd;
}

void hgCmdRewind(HGJContext *c)
{
    c->cmdEnd = c->mark;
    c->mark = -1;
}

void hgLogInfo(unsigned level, const char *msg)
{
    switch (level) {
    case 0:
        hgPrint(msg);
        break;
    case 1:
        hgPrintWarning(msg);
        break;
    case 2:
        hgPrintError(msg);
        break;
    }
}

void hgLog(unsigned level, const char *fmt, ...)
{
    char buf[100];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    switch (level) {
    case 0:
        hgPrint(buf);
        break;
    case 1:
        hgPrintWarning(buf);
        break;
    case 2:
        hgPrintError(buf);
        break;
    }
}
