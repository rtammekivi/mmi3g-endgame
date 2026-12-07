/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t09cde298 __asm__("d_09cde298");
extern const char m09538220[] __asm__("s_09538220");
extern const char m09538274[] __asm__("s_09538274");
extern const char m095382b0[] __asm__("s_095382b0");
extern const char m095382fc[] __asm__("s_095382fc");
extern const char m0953833c[] __asm__("s_0953833c");
extern const char m095383a0[] __asm__("s_095383a0");
extern const char m095383e4[] __asm__("s_095383e4");
extern const char m09538454[] __asm__("s_09538454");

typedef void (*VF1)(char *, int);
typedef void (*VF2)(char *, const int *);
typedef void (*VF3)(char *, const int *, const int *);
typedef void (*VF4)(char *, const int *, const int *);

void FUN_084bd908(char *self, const int *a, int err) __asm__("FUN_084bd908");
void FUN_084bd908(char *self, const int *a, int err)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09538220, *a, err);
    if (err == 0) {
        (*(VF1 *)(*(char **)(self + 20) + 16))(self + 20, *a == 2);
        (*(VF2 *)(*(char **)(self + 20) + 20))(self + 20, a);
    } else
        trace.error(m09538274, err);
}

void FUN_084bd9a0(char *self, const int *a, int err) __asm__("FUN_084bd9a0");
void FUN_084bd9a0(char *self, const int *a, int err)
{
    CHBTrace trace(&t09cde298);
    trace.info(m095382b0, *a, err);
    if (err == 0)
        (*(VF2 *)(*(char **)(self + 20) + 64 + 32))(self + 20, a);
    else
        trace.error(m095382fc, err);
}

void FUN_084bda2c(char *self, const int *a, const int *b, int err) __asm__("FUN_084bda2c");
void FUN_084bda2c(char *self, const int *a, const int *b, int err)
{
    CHBTrace trace(&t09cde298);
    trace.info(m0953833c, *a, *b, err);
    if (err == 0)
        (*(VF3 *)(*(char **)(self + 20) + 64 + 36))(self + 20, a, b);
    else
        trace.error(m095383a0, err);
}

void FUN_084bdac4(char *self, const int *a, const int *b, const int *c, int err) __asm__("FUN_084bdac4");
void FUN_084bdac4(char *self, const int *a, const int *b, const int *c, int err)
{
    CHBTrace trace(&t09cde298);
    trace.info(m095383e4, *a, *b, *c + 17, err);
    if (err == 0) {
        int zero = *b == 0;
        (*(VF4 *)(*(char **)(self + 20) + 64 + 56))(self + 20, a, &zero);
    } else
        trace.error(m09538454, err);
}
