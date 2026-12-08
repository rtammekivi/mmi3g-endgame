/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo trace088168d8 __asm__("d_09cfc2fc");
extern const char fmt088168d8a[] __asm__("s_09653e6c");
extern const char fmt088168d8b[] __asm__("s_09653ea0");
extern const char lit088168d8a[] __asm__("s_09652998");
extern const char lit088168d8b[] __asm__("s_096529a0");
extern const char lit088168d8c[] __asm__("s_096527bc");
const char *name088168d8(void *o) __asm__("FUN_0881f348");
typedef void (*Fn)(void *, CHBString *, int *);

void f088168d8(char *self, const CHBString *a, const CHBString *b, const CHBString *c, const int *d, const int *e) __asm__("FUN_088168d8");

void f088168d8(char *self, const CHBString *a, const CHBString *b, const CHBString *c, const int *d, const int *e)
{
    CHBTrace trace(&trace088168d8);
    if (trace.isEnabled(64)) {
        const char *n = name088168d8(self + 0x438);
        trace.debug(fmt088168d8a, n, a->c_str(), b->c_str(), c->c_str(), *d ? lit088168d8a : lit088168d8b, *e);
    }
    trace.info(fmt088168d8b);
    char *o = self + 0xe8;
    char *vt = *(char **)o + 124;
    CHBString s(lit088168d8c);
    int z = 0;
    (*(Fn *)(vt + 8))(o, &s, &z);
}

extern const CHBTraceInfo trace088181ec __asm__("d_09cfc284");
extern const char fmt088181ec[] __asm__("s_096547c4");
extern const char err088181ec[] __asm__("s_096524d0");
int find088181ec(void *list, void *key) __asm__("FUN_080949b0");
void drop088181ec(void *o) __asm__("FUN_08094a38");
void done088181ec(void *self) __asm__("FUN_08811e44");
void post088181ec(void *o, int a, int *b, int c) __asm__("FUN_088119d4");
void set088181ec(void *o, int a) __asm__("FUN_0881e4e0");
void fail088181ec(int a, const char *s) __asm__("FUN_08084cfc");

void f088181ec(char *self, char *p) __asm__("FUN_088181ec");

void f088181ec(char *self, char *p)
{
    CHBTrace trace(&trace088181ec);
    char *a = self + 0x4bc;
    int v = find088181ec(*(void **)(p + 20), a);
    if (v) {
        done088181ec(self);
        return;
    }
    char *b = self + 0x4cc;
    if (find088181ec(*(void **)(p + 20), b)) {
        if (*(int *)(self + 0x3a4)) {
            *(int *)(a + 32) = v;
            drop088181ec(b);
            int k = *(int *)(self + 0x29c);
            int t = v;
            post088181ec(self + 0xcc, k, &t, 1);
        }
    } else {
        char *c = self + 0x4e8;
        if (find088181ec(*(void **)(p + 20), c)) {
            if (*(int *)(self + 0x3a8)) {
                drop088181ec(c);
                set088181ec(self + 0x1c8, 8);
            }
        } else {
            trace.error(fmt088181ec);
            fail088181ec(0xb06, err088181ec);
        }
    }
}

extern const CHBTraceInfo trace088141c0 __asm__("d_09cfc4f4");
extern const char fmt088141c0a[] __asm__("s_09652fe0");
extern const char fmt088141c0b[] __asm__("s_09653008");
extern const char fmt088141c0c[] __asm__("s_0965303c");
extern const char lit088141c0[] __asm__("s_096527bc");
int get088141c0(void *o, int a) __asm__("FUN_088218f0");
CHBString name088141c0(void *o) __asm__("FUN_08820fa8");
void send088141c0(void *o, int k, const CHBString &a, const CHBString &b, int c, int d) __asm__("FUN_08821a58");
int next088141c0(void *o, int k) __asm__("FUN_08821ba8");
CHBString text088141c0(int k) __asm__("FUN_0881f864");
int test088141c0(void *o, int k, const CHBString *s) __asm__("FUN_088210f0");
void post088141c0(void *o, int a) __asm__("FUN_0881e4e0");
typedef void (*Fn2)(void *, void *);

void f088141c0(char *self) __asm__("FUN_088141c0");

void f088141c0(char *self)
{
    CHBTrace trace(&trace088141c0);
    trace.info(fmt088141c0a);
    trace.info(fmt088141c0b);
    char *o = self + 0x3b4;
    int k = get088141c0(o, 0);
    CHBString name = name088141c0(o);
    send088141c0(o, k, CHBString(name), CHBString(lit088141c0), 3, 0);
    int r = next088141c0(o, k);
    int bad;
    {
        CHBString t = text088141c0(r);
        bad = test088141c0(o, r, &t) ^ 1;
    }
    if (bad)
        trace.warning(fmt088141c0c);
    (*(Fn2 *)(*(int *)self + 0x140))(self, o);
    post088141c0(self + 0x1c8, 4);
}

extern const CHBTraceInfo trace08814310 __asm__("d_09cfc4e8");
extern const char fmt08814310[] __asm__("s_09653058");

void f08814310(char *self) __asm__("FUN_08814310");

void f08814310(char *self)
{
    CHBTrace trace(&trace08814310);
    trace.info(fmt08814310);
    trace.info(fmt088141c0b);
    char *o = self + 0x3b4;
    int k = get088141c0(o, 0);
    CHBString name = name088141c0(o);
    send088141c0(o, k, CHBString(name), CHBString(lit088141c0), 2, 0);
    int r = next088141c0(o, k);
    int bad;
    {
        CHBString t = text088141c0(r);
        bad = test088141c0(o, r, &t) ^ 1;
    }
    if (bad)
        trace.warning(fmt088141c0c);
    (*(Fn2 *)(*(int *)self + 0x140))(self, o);
    post088141c0(self + 0x1c8, 3);
}

extern const CHBTraceInfo trace08813218 __asm__("d_09cfc620");
extern const char fmt08813218a[] __asm__("s_09652cf8");
extern const char fmt08813218b[] __asm__("s_09652d10");
extern const char fmt08813218c[] __asm__("s_09652d2c");
extern const char fmt08813218d[] __asm__("s_09652d40");
void apply08813218(void *self) __asm__("FUN_088127bc");
void keep08813218(void *self, int *v) __asm__("FUN_0913d568");

void f08813218(char *self) __asm__("FUN_08813218");

void f08813218(char *self)
{
    CHBTrace trace(&trace08813218);
    if (trace.isEnabled(64)) {
        const char *n = name088168d8(self + 0x438);
        trace.debug(fmt08813218a, n);
    }
    CHBString *old = (CHBString *)(self + 0x340);
    int ne;
    {
        CHBString s(lit088168d8c);
        ne = *old != s;
    }
    if (ne) {
        CHBString *cur = (CHBString *)(self + 0x444);
        *cur = *old;
        if (trace.isEnabled(64))
            trace.debug(fmt08813218b, cur->c_str());
        if (trace.isEnabled(64)) {
            const char *n = name088168d8(self + 0x438);
            trace.debug(fmt08813218c, n);
        }
        apply08813218(self);
    } else {
        trace.info(fmt08813218d);
        int v = ne;
        keep08813218(self, &v);
    }
}
