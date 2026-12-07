/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct CountSub20A {
    char pad[52];
    int cnt;
};

class Obj20A {
public:
    char pad[252];
    CountSub20A sub;
};

void mapPut(void *m, const int *k, const int *v) __asm__("FUN_09219d28");
int strAssign(void *d, const void *s) __asm__("FUN_080641d0");

int put089839b0(char *self, const int *a, int u, const void *s) __asm__("FUN_089839b0");
int put089839b0(char *self, const int *a, int u, const void *s)
{
    int v = 10;
    mapPut(self + 16, &v, a);
    strAssign(self + 308, s);
    CountSub20A *p = (CountSub20A *)(self + 252);
    return ++p->cnt;
}

struct L24Obj20A {
    int count;
    int cap;
    char *data;
};

struct Inner20A {
    char pad[104];
    L24Obj20A list;
    char pad2[0x14c - 104 - sizeof(L24Obj20A)];
    int state;
};

struct Outer20A {
    char pad[20];
    Inner20A *in;
};

char *listIdx0883a074(L24Obj20A *l, int i) __asm__("FUN_0883a074");

int last0883b800(Outer20A *self, void *out) __asm__("FUN_0883b800");
int last0883b800(Outer20A *self, void *out)
{
    int ok = 1;
    Inner20A *in = self->in;
    L24Obj20A *l = &in->list;
    if (in->state == 2) {
        int n = l->count;
        if (n > 0) {
            char *e = listIdx0883a074(l, n - 1);
            strAssign(out, e + 4);
        } else
            ok = 0;
    } else
        ok = 0;
    return ok;
}

class Obj89888d4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(const int &a);
    char pad[0x17c + 40 - 4];
    char *m_1a4;
};

void callA091b5760(char *o, int a) __asm__("FUN_091b5760");
void callB091b5724(char *o, int a) __asm__("FUN_091b5724");
extern const CHBTraceInfo trace89888d4 __asm__("d_09d06b94");

void run089888d4(Obj89888d4 *self) __asm__("FUN_089888d4");
void run089888d4(Obj89888d4 *self)
{
    CHBTrace trace(&trace89888d4);
    self->v11(1);
    callA091b5760(self->m_1a4 + 0xe58, 0);
    callB091b5724(self->m_1a4 + 0xe58, 0);
}

int map0897a694(int v) __asm__("FUN_0897a694");
int map0897a694(int v)
{
    int r = -2;
    switch (v) {
    case 1: r = 58; break;
    case 2: r = 60; break;
    case 3: r = 55; break;
    case 4: r = 54; break;
    case 5: r = 62; break;
    case 6: r = 57; break;
    case 7: r = 56; break;
    case 8: r = 158; break;
    case 9: r = 157; break;
    case 10: r = 34; break;
    case 11: r = 31; break;
    case 12: r = 32; break;
    case 13: r = 33; break;
    }
    return r;
}

extern const CHBTraceInfo trace883e348 __asm__("d_09cfd4d8");
extern const char msg883e348a[] __asm__("s_09664db0");
extern const char msg883e348b[] __asm__("s_09664de0");
int getName08825314(void *o) __asm__("FUN_08825314");
void handle0883d84c(void *self, int c) __asm__("FUN_0883d84c");

void dispatch0883e348(char *self, const int *a, int c) __asm__("FUN_0883e348");
void dispatch0883e348(char *self, const int *a, int c)
{
    CHBTrace trace(&trace883e348);
    if (trace.isEnabled(64))
        trace.debug(msg883e348a, getName08825314(*(void **)(self + 0x300)));
    if (*a == 0)
        handle0883d84c(self, c);
    else
        trace.error(msg883e348b, *a);
}

extern char vtbl881e978[] __asm__("d_09657230");
extern const CHBTraceInfo trace881e978 __asm__("d_09cfc73c");
extern const char msg881e978[] __asm__("s_096572a0");
void stop8c779f8(void *o) __asm__("FUN_08c779f8");
void dtor8c779a4(void *o) __asm__("FUN_08c779a4");
void del807e414(void *o) __asm__("FUN_0807e414");
void member881e7a8(void *self) __asm__("FUN_0881e7a8");
void base881e8b4(void *self) __asm__("FUN_0881e8b4");

struct Dtor881e978 {
    void *vptr;
    char pad[16];
    void *m_20;
};

void dtor0881e978(Dtor881e978 *self) __asm__("FUN_0881e978");
void dtor0881e978(Dtor881e978 *self)
{
    self->vptr = vtbl881e978;
    {
        CHBTrace trace(&trace881e978);
        if (self->m_20) {
            stop8c779f8(self->m_20);
            if (trace.isEnabled(64))
                trace.debug(msg881e978);
            void *o = self->m_20;
            if (o) {
                dtor8c779a4(o);
                del807e414(o);
            }
        }
        member881e7a8(self);
    }
    base881e8b4(self);
}

extern const CHBTraceInfo trace89893f0 __asm__("d_09d06af8");
int strEq0806d7e8(const void *a, const void *b) __asm__("FUN_0806d7e8");

int find089893f0(void *self, L24Obj20A *list, const void *key) __asm__("FUN_089893f0");
int find089893f0(void *self, L24Obj20A *list, const void *key)
{
    CHBTrace trace(&trace89893f0);
    int n = list->count;
    for (int i = 0; i < n; i++)
        if (strEq0806d7e8(listIdx0883a074(list, i) + 4, key))
            return i;
    return -1;
}

extern char vtbl89836e8[] __asm__("d_096f8878");
extern const char str89836e8[] __asm__("d_09a6b4c0");
extern const CHBTraceInfo trace89836e8 __asm__("d_09d063a4");
void init899aed4(void *a, void *b) __asm__("FUN_0899aed4");
void init9218948(void *a, void *b) __asm__("FUN_09218948");
void init8078b38(void *a, const char *s) __asm__("FUN_08078b38");
void init9218468(void *a) __asm__("FUN_09218468");

void ctor089836e8(char *self) __asm__("FUN_089836e8");
void ctor089836e8(char *self)
{
    *(void **)self = vtbl89836e8;
    init899aed4(self + 4, self);
    init9218948(self + 16, self + 4);
    *(int *)(self + 0x130) = 0;
    init8078b38(self + 0x134, str89836e8);
    CHBTrace trace(&trace89836e8);
    init9218468(self + 16);
}

class Vt89718b8 {
public:
    virtual void v0();
    virtual void v1(int a);
};

extern const CHBTraceInfo trace89718b8 __asm__("d_09d05e74");
void setMode8967944(void *x, int a) __asm__("FUN_08967944");
Vt89718b8 *getW8967a14(void *x) __asm__("FUN_08967a14");
void *getA896807a(void *x) __asm__("FUN_0896807a");
void *getB8968066(void *x) __asm__("FUN_08968066");
void putA806de7c(void *o, int a, int *v) __asm__("FUN_0806de7c");
void putB84a3888(void *o, int a, int *v) __asm__("FUN_084a3888");

struct Own89718b8 {
    char pad[8];
    void *m_8;
};

void reset089718b8(Own89718b8 *self) __asm__("FUN_089718b8");
void reset089718b8(Own89718b8 *self)
{
    CHBTrace trace(&trace89718b8);
    setMode8967944(self->m_8, 1);
    getW8967a14(self->m_8)->v1(0);
    setMode8967944(self->m_8, 0);
    void *oa = getA896807a(self->m_8);
    int a = 0;
    putA806de7c(oa, 0, &a);
    void *ob = getB8968066(self->m_8);
    int b = 0;
    putB84a3888(ob, 0, &b);
}

extern const CHBTraceInfo trace898811c __asm__("d_09d06a14");
extern const char msg898811c[] __asm__("s_096fc768");
void append8064d54(void *o, const void *s) __asm__("FUN_08064d54");

void join0898811c(void *self, L24Obj20A *list, void *out) __asm__("FUN_0898811c");
void join0898811c(void *self, L24Obj20A *list, void *out)
{
    CHBTrace trace(&trace898811c);
    for (int i = 0; i < list->count;) {
        if (trace.isEnabled(64))
            trace.debug(msg898811c, *(char **)(listIdx0883a074(list, i) + 4) + 17);
        append8064d54(out, listIdx0883a074(list, i++) + 4);
    }
}
