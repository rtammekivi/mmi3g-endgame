/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t08785644 __asm__("d_09cf8824");
extern const char s08785644a[] __asm__("s_095f0bd0");
extern const char s08785644b[] __asm__("s_095f0c08");
extern const char s08785644c[] __asm__("s_095f0c24");
extern const char s08785644d[] __asm__("s_095f0c44");
extern const char s08785644e[] __asm__("s_095f0c7c");
extern const char s08785644f[] __asm__("s_095f0ca4");
extern const char s08785644g[] __asm__("s_095f0cc8");
char *e08785644(char *l, int i) __asm__("FUN_0878560c");
void sr08785644(void *o, const int &v) __asm__("FUN_084622e4");
void sp08785644(void *o, const int &v) __asm__("FUN_0846231c");

struct M08785644 {
    char pad[0x198];
    int pm;
};

struct V08785644 {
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(int v);
};

void f08785644(char *self, int *key) __asm__("FUN_08785644");
void f08785644(char *self, int *key)
{
    CHBTrace trace(&t08785644);
    if (trace.isEnabled(64))
        trace.debug(s08785644a, *key, (*(M08785644 **)(self + 8))->pm);
    char *l = *(char **)(self + 8) + 0x17c;
    if (*key >= 0 && *key < *(int *)l) {
        char *e = e08785644(l, *key);
        *(int *)(self + 0x4b0) = 1;
        *(int *)(self + 0x4b4) = 1;
        if (*(int *)(e + 8) == 2) {
            trace.info(s08785644b);
            int on;
            sr08785644(*(void **)(self + 20), on = 1);
        } else {
            trace.info(s08785644c);
            int off;
            sr08785644(*(void **)(self + 20), off = 0);
        }
        int k = *key;
        if (k == 0) {
            trace.info(s08785644d);
            int z;
            sp08785644(*(void **)(self + 20), z = k);
        } else if (*(int *)(e + 4) == 1) {
            trace.info(s08785644e);
            int t;
            sp08785644(*(void **)(self + 20), t = 2);
        } else {
            trace.info(s08785644f);
            int o;
            sp08785644(*(void **)(self + 20), o = 1);
        }
    } else {
        trace.error(s08785644g, *key, *(int *)l);
        return;
    }
    (*(V08785644 **)(self + 8))->v16(*key);
}
