/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:       _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"
struct V0812a128 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812a128 {
    virtual void v0(); virtual void v1(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812a128 __asm__("d_09a6ced4");
CHBString str0812a128(int v) __asm__("FUN_083431e0");
extern const char fmt10812a128[] __asm__("s_093edde0");
extern const char fmt20812a128[] __asm__("s_093ede08");
extern const char fmt30812a128[] __asm__("s_093ede38");
void fail0812a128(char *p, int code) __asm__("FUN_0816e074");
void f0812a128(char *self, int v) __asm__("FUN_0812a128");
void f0812a128(char *self, int v)
{
    CHBTrace t(&info0812a128);
    if (t.isEnabled(64))
        t.debug(fmt10812a128, str0812a128(v).c_str());
    if ((*(V0812a128 **)(self + 4796))->test())
        (*(W0812a128 **)(self + 4744))->put(v);
    else {
        t.warning(fmt20812a128, str0812a128(v).c_str());
        t.warning(fmt30812a128);
        fail0812a128(self + 20, 64);
    }
}

struct V0812a210 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812a210 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812a210 __asm__("d_09a6ced4");
CHBString str0812a210(int v) __asm__("FUN_0833e0d8");
extern const char fmt10812a210[] __asm__("s_093ede5c");
extern const char fmt20812a210[] __asm__("s_093ede88");
extern const char fmt30812a210[] __asm__("s_093edec4");
void fail0812a210(char *p, int code) __asm__("FUN_0816e074");
void f0812a210(char *self, int v) __asm__("FUN_0812a210");
void f0812a210(char *self, int v)
{
    CHBTrace t(&info0812a210);
    if (t.isEnabled(64))
        t.debug(fmt10812a210, str0812a210(v).c_str());
    if ((*(V0812a210 **)(self + 4796))->test())
        (*(W0812a210 **)(self + 4744))->put(v);
    else {
        t.warning(fmt20812a210, str0812a210(v).c_str());
        t.warning(fmt30812a210);
        fail0812a210(self + 20, 2);
    }
}

struct V0812cc7c {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812cc7c {
    virtual void v0(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812cc7c __asm__("d_09a6ce8c");
CHBString str0812cc7c(int v) __asm__("FUN_083431e0");
extern const char fmt10812cc7c[] __asm__("s_093ef3c4");
extern const char fmt20812cc7c[] __asm__("s_093ef3e0");
extern const char fmt30812cc7c[] __asm__("s_093ef404");
void fail0812cc7c(char *p, int code) __asm__("FUN_0816e074");
void f0812cc7c(char *self, int v) __asm__("FUN_0812cc7c");
void f0812cc7c(char *self, int v)
{
    CHBTrace t(&info0812cc7c);
    if (t.isEnabled(64))
        t.debug(fmt10812cc7c, str0812cc7c(v).c_str());
    if ((*(V0812cc7c **)(self + 4796))->test())
        (*(W0812cc7c **)(self + 4764))->put(v);
    else {
        t.warning(fmt20812cc7c, str0812cc7c(v).c_str());
        t.warning(fmt30812cc7c);
        fail0812cc7c(self + 20, 62);
    }
}

struct V0812d130 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812d130 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812d130 __asm__("d_09a6ce8c");
CHBString str0812d130(int v) __asm__("FUN_083431e0");
extern const char fmt10812d130[] __asm__("s_093ef5e4");
extern const char fmt20812d130[] __asm__("s_093ef60c");
extern const char fmt30812d130[] __asm__("s_093ef63c");
void fail0812d130(char *p, int code) __asm__("FUN_0816e074");
void f0812d130(char *self, int v) __asm__("FUN_0812d130");
void f0812d130(char *self, int v)
{
    CHBTrace t(&info0812d130);
    if (t.isEnabled(64))
        t.debug(fmt10812d130, str0812d130(v).c_str());
    if ((*(V0812d130 **)(self + 4796))->test())
        (*(W0812d130 **)(self + 4764))->put(v);
    else {
        t.warning(fmt20812d130, str0812d130(v).c_str());
        t.warning(fmt30812d130);
        fail0812d130(self + 20, 40);
    }
}

struct V0812df10 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812df10 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812df10 __asm__("d_09a6ce44");
CHBString str0812df10(int v) __asm__("FUN_0833e0d8");
extern const char fmt10812df10[] __asm__("s_093efb50");
extern const char fmt20812df10[] __asm__("s_093efb74");
extern const char fmt30812df10[] __asm__("s_093efba8");
void fail0812df10(char *p, int code) __asm__("FUN_0816e074");
void f0812df10(char *self, int v) __asm__("FUN_0812df10");
void f0812df10(char *self, int v)
{
    CHBTrace t(&info0812df10);
    if (t.isEnabled(64))
        t.debug(fmt10812df10, str0812df10(v).c_str());
    if ((*(V0812df10 **)(self + 4796))->test())
        (*(W0812df10 **)(self + 4752))->put(v);
    else {
        t.warning(fmt20812df10, str0812df10(v).c_str());
        t.warning(fmt30812df10);
        fail0812df10(self + 20, 34);
    }
}

struct V0812ecd8 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812ecd8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812ecd8 __asm__("d_09a6ce74");
CHBString str0812ecd8(int v) __asm__("FUN_0833e0d8");
extern const char fmt10812ecd8[] __asm__("s_093f00a4");
extern const char fmt20812ecd8[] __asm__("s_093f00c8");
extern const char fmt30812ecd8[] __asm__("s_093f00fc");
void fail0812ecd8(char *p, int code) __asm__("FUN_0816e074");
void f0812ecd8(char *self, int v) __asm__("FUN_0812ecd8");
void f0812ecd8(char *self, int v)
{
    CHBTrace t(&info0812ecd8);
    if (t.isEnabled(64))
        t.debug(fmt10812ecd8, str0812ecd8(v).c_str());
    if ((*(V0812ecd8 **)(self + 4796))->test())
        (*(W0812ecd8 **)(self + 4756))->put(v);
    else {
        t.warning(fmt20812ecd8, str0812ecd8(v).c_str());
        t.warning(fmt30812ecd8);
        fail0812ecd8(self + 20, 56);
    }
}
