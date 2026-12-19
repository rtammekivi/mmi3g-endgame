/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN9O08fbfa90C1Ei=0x08fd14c4 _Znwj=0x0807e738 _ZN9O08fbfb78C1Ei=0x08fd14c4 _Znwj=0x0807e738 _ZN9O08fbfc60C1Ei=0x08fd14c4 _Znwj=0x0807e738 _ZN9O08fbfe60C1Ei=0x08fd14c4 _Znwj=0x0807e738 _ZN9O08fc0024C1Ei=0x08fd14c4 _Znwj=0x0807e738 _ZN9O08fc01d8C1Ei=0x08fd14c4 _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
void *operator new(unsigned int) throw();
extern const CHBTraceInfo trace08fbfa90 __asm__("d_09d7881c");
extern const char e108fbfa90[] __asm__("s_09963238");
extern const char e208fbfa90[] __asm__("s_0996326c");
struct O08fbfa90 { char b[8]; O08fbfa90(int); };
typedef int (*vf08fbfa90)(void *, O08fbfa90 *);
void f08fbfa90(void *self, void *p, int x) __asm__("FUN_08fbfa90");
void f08fbfa90(void *self, void *p, int x)
{
    CHBTrace trace(&trace08fbfa90);
    if (p) {
        if (!x)
            trace.error(e108fbfa90);
        else if (((vf08fbfa90 *)(*(char **)p + 64))[52 / 4](p, new O08fbfa90(x)) != 1)
            trace.error(e208fbfa90);
    }
}

extern const CHBTraceInfo trace08fbfb78 __asm__("d_09d78900");
extern const char e108fbfb78[] __asm__("s_099632ac");
extern const char e208fbfb78[] __asm__("s_099632dc");
struct O08fbfb78 { char b[8]; O08fbfb78(int); };
typedef int (*vf08fbfb78)(void *, O08fbfb78 *);
void f08fbfb78(void *self, void *p, int x) __asm__("FUN_08fbfb78");
void f08fbfb78(void *self, void *p, int x)
{
    CHBTrace trace(&trace08fbfb78);
    if (p) {
        if (!x)
            trace.error(e108fbfb78);
        else if (((vf08fbfb78 *)(*(char **)p + 64))[16 / 4](p, new O08fbfb78(x)) != 1)
            trace.error(e208fbfb78);
    }
}

extern const CHBTraceInfo trace08fbfc60 __asm__("d_09d788f4");
extern const char e108fbfc60[] __asm__("s_0996331c");
extern const char e208fbfc60[] __asm__("s_09963350");
struct O08fbfc60 { char b[8]; O08fbfc60(int); };
typedef int (*vf08fbfc60)(void *, O08fbfc60 *);
void f08fbfc60(void *self, void *p, int x) __asm__("FUN_08fbfc60");
void f08fbfc60(void *self, void *p, int x)
{
    CHBTrace trace(&trace08fbfc60);
    if (p) {
        if (!x)
            trace.error(e108fbfc60);
        else if (((vf08fbfc60 *)(*(char **)p + 64))[20 / 4](p, new O08fbfc60(x)) != 1)
            trace.error(e208fbfc60);
    }
}

extern const CHBTraceInfo trace08fbfe60 __asm__("d_09d788ac");
extern const char e108fbfe60[] __asm__("s_09963450");
extern const char e208fbfe60[] __asm__("s_09963480");
struct O08fbfe60 { char b[8]; O08fbfe60(int); };
typedef int (*vf08fbfe60)(void *, O08fbfe60 *);
void f08fbfe60(void *self, void *p, int x) __asm__("FUN_08fbfe60");
void f08fbfe60(void *self, void *p, int x)
{
    CHBTrace trace(&trace08fbfe60);
    if (p) {
        if (!x)
            trace.error(e108fbfe60);
        else if (((vf08fbfe60 *)(*(char **)p + 64))[24 / 4](p, new O08fbfe60(x)) != 1)
            trace.error(e208fbfe60);
    }
}

extern const CHBTraceInfo trace08fc0024 __asm__("d_09d788a0");
extern const char e108fc0024[] __asm__("s_09963584");
extern const char e208fc0024[] __asm__("s_099635b8");
struct O08fc0024 { char b[8]; O08fc0024(int); };
typedef int (*vf08fc0024)(void *, O08fc0024 *);
void f08fc0024(void *self, void *p, int x) __asm__("FUN_08fc0024");
void f08fc0024(void *self, void *p, int x)
{
    CHBTrace trace(&trace08fc0024);
    if (p) {
        if (!x)
            trace.error(e108fc0024);
        else if (((vf08fc0024 *)(*(char **)p + 64))[32 / 4](p, new O08fc0024(x)) != 1)
            trace.error(e208fc0024);
    }
}

extern const CHBTraceInfo trace08fc01d8 __asm__("d_09d788b8");
extern const char e108fc01d8[] __asm__("s_0996369c");
extern const char e208fc01d8[] __asm__("s_099636cc");
struct O08fc01d8 { char b[8]; O08fc01d8(int); };
typedef int (*vf08fc01d8)(void *, O08fc01d8 *);
void f08fc01d8(void *self, void *p, int x) __asm__("FUN_08fc01d8");
void f08fc01d8(void *self, void *p, int x)
{
    CHBTrace trace(&trace08fc01d8);
    if (p) {
        if (!x)
            trace.error(e108fc01d8);
        else if (((vf08fc01d8 *)(*(char **)p + 64))[28 / 4](p, new O08fc01d8(x)) != 1)
            trace.error(e208fc01d8);
    }
}
