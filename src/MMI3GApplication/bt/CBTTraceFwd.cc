/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t09cdd180 __asm__("d_09cdd180");
extern const CHBTraceInfo t09cddb0c __asm__("d_09cddb0c");
extern const CHBTraceInfo t09cdd1b4 __asm__("d_09cdd1b4");
extern const CHBTraceInfo t09cde298 __asm__("d_09cde298");
extern const CHBTraceInfo t09cdda94 __asm__("d_09cdda94");
extern const char m095260a0[] __asm__("s_095260a0");
extern const char m09537cec[] __asm__("s_09537cec");
extern const char m09537d98[] __asm__("s_09537d98");
extern const char m09537e80[] __asm__("s_09537e80");
extern const char m09537f9c[] __asm__("s_09537f9c");
extern const char m09537c70[] __asm__("s_09537c70");
extern const char m09537f0c[] __asm__("s_09537f0c");
extern const char m09538104[] __asm__("s_09538104");

extern const CHBTraceInfo t09cde244 __asm__("d_09cde244");
extern const CHBTraceInfo t09cddca4 __asm__("d_09cddca4");
extern const char m09538074[] __asm__("s_09538074");

extern "C" {
int N0807e738(int) __asm__("FUN_0807e738");
void K084bba98(int, int) __asm__("FUN_084bba98");
int G084bc6e4(int, int) __asm__("FUN_084bc6e4");
int F084bf42c(int, int, int, int) __asm__("FUN_084bf42c");
int F084a47dc(int, int, int) __asm__("FUN_084a47dc");
typedef void (*VFn3)(int, int, int);
int F084be7a8(int, int) __asm__("FUN_084be7a8");
int F084be71c(int, int) __asm__("FUN_084be71c");
int F08f73058(int, int) __asm__("FUN_08f73058");
void F084cda78(int, int) __asm__("FUN_084cda78");
int F084be834(int, int, int) __asm__("FUN_084be834");
int F084c0630(int, int, int) __asm__("FUN_084c0630");
int F084be660(int, int, int) __asm__("FUN_084be660");
int F084a349c(int, int, int, int) __asm__("FUN_084a349c");
int F084a2630(int, int, int, int) __asm__("FUN_084a2630");
typedef void (*VFn)(int, int);
}

void FUN_08492af0(int a) __asm__("FUN_08492af0");
void FUN_08492af0(int a)
{
    CHBTrace trace(&t09cdd180);
    (*(VFn *)(*(char **)(a + 20) + 16))(a + 20, 1);
}

void FUN_084a1054(int a) __asm__("FUN_084a1054");
void FUN_084a1054(int a)
{
    CHBTrace trace(&t09cddb0c);
    const int &v = *(const int *)(a + 0x144);
    F08f73058(a + 0xa8, v);
}

void FUN_08497b24(int a) __asm__("FUN_08497b24");
void FUN_08497b24(int a)
{
    CHBTrace trace(&t09cdd1b4);
    trace.info(m095260a0);
    (*(VFn *)(*(char **)a + 0x174))(a, 0);
}

void FUN_084bcfc4(int a) __asm__("FUN_084bcfc4");
void FUN_084bcfc4(int a)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537cec);
    F084be7a8(a + 0x98, 0);
}

void FUN_084bd0c8(int a) __asm__("FUN_084bd0c8");
void FUN_084bd0c8(int a)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537d98);
    F084be71c(a + 0x98, 0);
}

void FUN_084bd24c(int a) __asm__("FUN_084bd24c");
void FUN_084bd24c(int a)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537e80);
    const int &v = *(const int *)(a + 0x134);
    F08f73058(a + 0x98, v);
}

void FUN_084bd470(int a, const int *b) __asm__("FUN_084bd470");
void FUN_084bd470(int a, const int *b)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537f9c, *b);
    F084cda78(a + 20, 5);
}

void FUN_084bcecc(int a, const int *b) __asm__("FUN_084bcecc");
void FUN_084bcecc(int a, const int *b)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537c70, *b);
    F084be834(a + 0x98, (int)b, 0);
}

void FUN_084bd368(int a, const int *b) __asm__("FUN_084bd368");
void FUN_084bd368(int a, const int *b)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537f0c, *b);
    F084c0630(a + 0x98, (int)b, 0);
}

void FUN_084bd6e4(int a, const int *b) __asm__("FUN_084bd6e4");
void FUN_084bd6e4(int a, const int *b)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09538104, *b);
    F084be660(a + 0x98, (int)b, 0);
}

void FUN_084a14b8(int a, int b, int c) __asm__("FUN_084a14b8");
void FUN_084a14b8(int a, int b, int c)
{
    CHBTrace trace(&t09cddb0c);
    F084a349c(a + 0xa8, b, c, 0);
}

void FUN_084a1664(int a, int b, int c) __asm__("FUN_084a1664");
void FUN_084a1664(int a, int b, int c)
{
    CHBTrace trace(&t09cddb0c);
    F084a2630(a + 0xa8, b, c, 0);
}

void FUN_0849fba8(int a, int b, int c) __asm__("FUN_0849fba8");
void FUN_0849fba8(int a, int b, int c)
{
    CHBTrace trace(&t09cdda94);
    if (c == 0)
        (*(VFn *)(*(char **)(a + 20) + 36))(a + 20, b);
}

void FUN_084a1818(int a, int b, int c) __asm__("FUN_084a1818");
void FUN_084a1818(int a, int b, int c)
{
    CHBTrace trace(&t09cddb0c);
    if (c == 0)
        (*(VFn *)(*(char **)(a + 20) + 32))(a + 20, b);
}

void FUN_084bc00c(int a) __asm__("FUN_084bc00c");
void FUN_084bc00c(int a)
{
    CHBTrace trace(&t09cde244);
    int target = a + 0x88;
    int p = N0807e738(8);
    if (p)
        K084bba98(p, 1);
    G084bc6e4(target, p);
}

void FUN_084bc07c(int a) __asm__("FUN_084bc07c");
void FUN_084bc07c(int a)
{
    CHBTrace trace(&t09cde244);
    int target = a + 0x88;
    int p = N0807e738(8);
    if (p)
        K084bba98(p, 0);
    G084bc6e4(target, p);
}

void FUN_084a17b0(int a, int b, int c, int d) __asm__("FUN_084a17b0");
void FUN_084a17b0(int a, int b, int c, int d)
{
    CHBTrace trace(&t09cddb0c);
    if (d == 0) {
        char *vt = *(char **)(a + 20) + 124;
        (*(VFn3 *)(vt + 4))(a + 20, b, c);
    }
}

void FUN_084a8d1c(int a, int b, const int *c, int d) __asm__("FUN_084a8d1c");
void FUN_084a8d1c(int a, int b, const int *c, int d)
{
    CHBTrace trace(&t09cddca4);
    if (*c == 0)
        (*(VFn3 *)(*(char **)a + 0x18c))(a, b, d);
}

void FUN_084a8d88(int a, int b, const int *c, int d) __asm__("FUN_084a8d88");
void FUN_084a8d88(int a, int b, const int *c, int d)
{
    CHBTrace trace(&t09cddca4);
    if (*c == 0)
        (*(VFn3 *)(*(char **)a + 0x190))(a, b, d);
}

void FUN_084bd5e4(int a, const int *b, const int *c) __asm__("FUN_084bd5e4");
void FUN_084bd5e4(int a, const int *b, const int *c)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09538074, *b, *c);
    F084bf42c(a + 0x98, (int)b, (int)c, 0);
}

void FUN_084a0fe4(int a, int b) __asm__("FUN_084a0fe4");
void FUN_084a0fe4(int a, int b)
{
    CHBTrace trace(&t09cddb0c);
    (*(VFn *)(*(char **)(a + 20) + 28))(a + 20, 1);
    int *slot = (int *)(a + 0x13c);
    slot[2] = F084a47dc(a + 0xa8, b, 0);
}
