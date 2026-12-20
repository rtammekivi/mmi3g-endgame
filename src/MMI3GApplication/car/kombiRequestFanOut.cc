/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SKombiSink {
    void (**vt)(SKombiSink *, const int &);
};

struct SKombiFan {
    char pad[0x250];
    SKombiSink *first;
    SKombiSink *second;
};

extern const CHBTraceInfo traceLanguageOff __asm__("d_09cfe3d4");
extern const char sLanguageOff[] __asm__("s_09672054");
extern const CHBTraceInfo traceKombiFan20 __asm__("d_09cfe368");
extern const CHBTraceInfo traceKombiFan17 __asm__("d_09cfe38c");
extern const char sKombiFan17[] __asm__("s_0967212c");
extern const CHBTraceInfo traceKombiFan18 __asm__("d_09cfe380");
extern const char sKombiFan18[] __asm__("s_09672150");
const char *kombiLanguageName(int v) __asm__("FUN_08864f5c");
const char *kombiName17(int v) __asm__("FUN_0886518c");
const char *kombiName18(int v) __asm__("FUN_08865160");
void requestLanguageOff(SKombiFan *self, const int &v) __asm__("FUN_0885cfd4");
void fanKombi20(SKombiFan *self, const int &v) __asm__("FUN_0885d030");
void fanKombi17(SKombiFan *self, const int &v) __asm__("FUN_0885d304");
void fanKombi18(SKombiFan *self, const int &v) __asm__("FUN_0885d384");

void requestLanguageOff(SKombiFan *self, const int &v)
{
    CHBTrace trace(&traceLanguageOff);
    trace.error(sLanguageOff, kombiLanguageName(v));
}

void fanKombi20(SKombiFan *self, const int &v)
{
    CHBTrace trace(&traceKombiFan20);
    self->first->vt[20](self->first, v);
    self->second->vt[20](self->second, v);
}

void fanKombi17(SKombiFan *self, const int &v)
{
    CHBTrace trace(&traceKombiFan17);
    trace.info(sKombiFan17, kombiName17(v));
    self->first->vt[17](self->first, v);
    self->second->vt[17](self->second, v);
}

void fanKombi18(SKombiFan *self, const int &v)
{
    CHBTrace trace(&traceKombiFan18);
    trace.info(sKombiFan18, kombiName18(v));
    self->first->vt[18](self->first, v);
    self->second->vt[18](self->second, v);
}
