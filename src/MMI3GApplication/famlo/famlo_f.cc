/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct V08129548 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W08129548 {
    virtual void v0(); virtual void v1(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info08129548 __asm__("d_09a6cf1c");
extern const char fmt108129548[] __asm__("s_093ed744");
extern const char fmt208129548[] __asm__("s_093ed764");
extern const char fmt308129548[] __asm__("s_093ed78c");
void fail08129548(char *p, int code) __asm__("FUN_0816e074");
void f08129548(char *self, int *v) __asm__("FUN_08129548");
void f08129548(char *self, int *v)
{
    CHBTrace t(&info08129548);
    if (t.isEnabled(64))
        t.debug(fmt108129548, *v);
    if ((*(V08129548 **)(self + 4796))->test())
        (*(W08129548 **)(self + 4772))->put(*v);
    else {
        t.warning(fmt208129548, *v);
        t.warning(fmt308129548);
        fail08129548(self + 20, 18);
    }
}

struct V08129944 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W08129944 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info08129944 __asm__("d_09a6ceec");
extern const char fmt108129944[] __asm__("s_093ed8e0");
extern const char fmt208129944[] __asm__("s_093ed90c");
extern const char fmt308129944[] __asm__("s_093ed940");
void fail08129944(char *p, int code) __asm__("FUN_0816e074");
void f08129944(char *self, int *v) __asm__("FUN_08129944");
void f08129944(char *self, int *v)
{
    CHBTrace t(&info08129944);
    if (t.isEnabled(64))
        t.debug(fmt108129944, *v);
    if ((*(V08129944 **)(self + 4796))->test())
        (*(W08129944 **)(self + 4776))->put(*v);
    else {
        t.warning(fmt208129944, *v);
        t.warning(fmt308129944);
        fail08129944(self + 20, 31);
    }
}

struct V08129aac {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W08129aac {
    virtual void v0(); virtual void v1(); virtual void v2(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info08129aac __asm__("d_09a6ceec");
extern const char fmt108129aac[] __asm__("s_093ed9f0");
extern const char fmt208129aac[] __asm__("s_093eda18");
extern const char fmt308129aac[] __asm__("s_093eda48");
void fail08129aac(char *p, int code) __asm__("FUN_0816e074");
void f08129aac(char *self, int *v) __asm__("FUN_08129aac");
void f08129aac(char *self, int *v)
{
    CHBTrace t(&info08129aac);
    if (t.isEnabled(64))
        t.debug(fmt108129aac, *v);
    if ((*(V08129aac **)(self + 4796))->test())
        (*(W08129aac **)(self + 4776))->put(*v);
    else {
        t.warning(fmt208129aac, *v);
        t.warning(fmt308129aac);
        fail08129aac(self + 20, 32);
    }
}

struct V08129dc8 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W08129dc8 {
    virtual void v0(); virtual void v1(); virtual void v2(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info08129dc8 __asm__("d_09a6ceec");
extern const char fmt108129dc8[] __asm__("s_093edbd0");
extern const char fmt208129dc8[] __asm__("s_093edbf8");
extern const char fmt308129dc8[] __asm__("s_093edc28");
void fail08129dc8(char *p, int code) __asm__("FUN_0816e074");
void f08129dc8(char *self, int *v) __asm__("FUN_08129dc8");
void f08129dc8(char *self, int *v)
{
    CHBTrace t(&info08129dc8);
    if (t.isEnabled(64))
        t.debug(fmt108129dc8, *v);
    if ((*(V08129dc8 **)(self + 4796))->test())
        (*(W08129dc8 **)(self + 4748))->put(*v);
    else {
        t.warning(fmt208129dc8, *v);
        t.warning(fmt308129dc8);
        fail08129dc8(self + 20, 4);
    }
}

struct V08129f30 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W08129f30 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info08129f30 __asm__("d_09a6ceec");
extern const char fmt108129f30[] __asm__("s_093edcc8");
extern const char fmt208129f30[] __asm__("s_093edcec");
extern const char fmt308129f30[] __asm__("s_093edd18");
void fail08129f30(char *p, int code) __asm__("FUN_0816e074");
void f08129f30(char *self, int *v) __asm__("FUN_08129f30");
void f08129f30(char *self, int *v)
{
    CHBTrace t(&info08129f30);
    if (t.isEnabled(64))
        t.debug(fmt108129f30, *v);
    if ((*(V08129f30 **)(self + 4796))->test())
        (*(W08129f30 **)(self + 4748))->put(*v);
    else {
        t.warning(fmt208129f30, *v);
        t.warning(fmt308129f30);
        fail08129f30(self + 20, 1);
    }
}

struct V0812c7a8 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812c7a8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812c7a8 __asm__("d_09a6ce8c");
extern const char fmt10812c7a8[] __asm__("s_093ef024");
extern const char fmt20812c7a8[] __asm__("s_093ef048");
extern const char fmt30812c7a8[] __asm__("s_093ef074");
void fail0812c7a8(char *p, int code) __asm__("FUN_0816e074");
void f0812c7a8(char *self, int *v) __asm__("FUN_0812c7a8");
void f0812c7a8(char *self, int *v)
{
    CHBTrace t(&info0812c7a8);
    if (t.isEnabled(64))
        t.debug(fmt10812c7a8, *v);
    if ((*(V0812c7a8 **)(self + 4796))->test())
        (*(W0812c7a8 **)(self + 4764))->put(*v);
    else {
        t.warning(fmt20812c7a8, *v);
        t.warning(fmt30812c7a8);
        fail0812c7a8(self + 20, 38);
    }
}

struct V0812dc48 {
    virtual void v0(); virtual void v1(); 
    virtual int test();
};
struct W0812dc48 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); 
    virtual void put(int v);
};
extern const CHBTraceInfo info0812dc48 __asm__("d_09a6ce44");
extern const char fmt10812dc48[] __asm__("s_093ef9c8");
extern const char fmt20812dc48[] __asm__("s_093ef9ec");
extern const char fmt30812dc48[] __asm__("s_093efa20");
void fail0812dc48(char *p, int code) __asm__("FUN_0816e074");
void f0812dc48(char *self, int *v) __asm__("FUN_0812dc48");
void f0812dc48(char *self, int *v)
{
    CHBTrace t(&info0812dc48);
    if (t.isEnabled(64))
        t.debug(fmt10812dc48, *v);
    if ((*(V0812dc48 **)(self + 4796))->test())
        (*(W0812dc48 **)(self + 4752))->put(*v);
    else {
        t.warning(fmt20812dc48, *v);
        t.warning(fmt30812dc48);
        fail0812dc48(self + 20, 58);
    }
}
