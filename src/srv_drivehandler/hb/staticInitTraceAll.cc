/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms:  */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080507d4");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08050870");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_0805b3fc");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_0805b40c");

extern const CHBTraceInfo trace08046b10 __asm__("d_080802f8");
extern const char name08046b10[] __asm__("s_08075d80");
void staticInit08046b10(int initialize, int priority) __asm__("FUN_08046b10");

void staticInit08046b10(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace08046b10, name08046b10);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace08046b10);
}

void globalInit08046b10() __asm__("FUN_08046b74");

void globalInit08046b10()
{
    staticInit08046b10(1, 0xffff);
}

void globalFini08046b10() __asm__("FUN_08046b90");

void globalFini08046b10()
{
    staticInit08046b10(0, 0xffff);
}

extern const CHBTraceInfo trace0804995c __asm__("d_0808033c");
extern const char name0804995c[] __asm__("s_0807637c");
void staticInit0804995c(int initialize, int priority) __asm__("FUN_0804995c");

void staticInit0804995c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace0804995c, name0804995c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace0804995c);
}

void globalInit0804995c() __asm__("FUN_080499c0");

void globalInit0804995c()
{
    staticInit0804995c(1, 0xffff);
}

void globalFini0804995c() __asm__("FUN_080499dc");

void globalFini0804995c()
{
    staticInit0804995c(0, 0xffff);
}

extern const CHBTraceInfo trace0804c264 __asm__("d_080804f4");
extern const char name0804c264[] __asm__("s_08076754");
void staticInit0804c264(int initialize, int priority) __asm__("FUN_0804c264");

void staticInit0804c264(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0804c264, name0804c264);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0804c264);
}

void globalInit0804c264() __asm__("FUN_0804c2c8");

void globalInit0804c264()
{
    staticInit0804c264(1, 0xffff);
}

void globalFini0804c264() __asm__("FUN_0804c2e4");

void globalFini0804c264()
{
    staticInit0804c264(0, 0xffff);
}

extern const CHBTraceInfo trace0804c89c __asm__("d_08080500");
extern const char name0804c89c[] __asm__("s_080767e8");
void staticInit0804c89c(int initialize, int priority) __asm__("FUN_0804c89c");

void staticInit0804c89c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0804c89c, name0804c89c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0804c89c);
}

void globalInit0804c89c() __asm__("FUN_0804c900");

void globalInit0804c89c()
{
    staticInit0804c89c(1, 0xffff);
}

void globalFini0804c89c() __asm__("FUN_0804c91c");

void globalFini0804c89c()
{
    staticInit0804c89c(0, 0xffff);
}

extern const CHBTraceInfo trace0804eec8 __asm__("d_08080610");
extern const char name0804eec8[] __asm__("s_08076a6c");
void staticInit0804eec8(int initialize, int priority) __asm__("FUN_0804eec8");

void staticInit0804eec8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0804eec8, name0804eec8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0804eec8);
}

void globalInit0804eec8() __asm__("FUN_0804ef2c");

void globalInit0804eec8()
{
    staticInit0804eec8(1, 0xffff);
}

void globalFini0804eec8() __asm__("FUN_0804ef48");

void globalFini0804eec8()
{
    staticInit0804eec8(0, 0xffff);
}

extern const CHBTraceInfo trace0805746c __asm__("d_080806c4");
extern const char name0805746c[] __asm__("s_08077698");
void staticInit0805746c(int initialize, int priority) __asm__("FUN_0805746c");

void staticInit0805746c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&trace0805746c, name0805746c);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&trace0805746c);
}

void globalInit0805746c() __asm__("FUN_080574d0");

void globalInit0805746c()
{
    staticInit0805746c(1, 0xffff);
}

void globalFini0805746c() __asm__("FUN_080574ec");

void globalFini0805746c()
{
    staticInit0805746c(0, 0xffff);
}

extern const CHBTraceInfo trace0805b270 __asm__("d_08080738");
extern const char name0805b270[] __asm__("s_08077c98");
void staticInit0805b270(int initialize, int priority) __asm__("FUN_0805b270");

void staticInit0805b270(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0805b270, name0805b270);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0805b270);
}

void globalInit0805b270() __asm__("FUN_0805b2d4");

void globalInit0805b270()
{
    staticInit0805b270(1, 0xffff);
}

void globalFini0805b270() __asm__("FUN_0805b2f0");

void globalFini0805b270()
{
    staticInit0805b270(0, 0xffff);
}

extern const CHBTraceInfo trace0805f6cc __asm__("d_080807ec");
extern const char name0805f6cc[] __asm__("s_0807847c");
void staticInit0805f6cc(int initialize, int priority) __asm__("FUN_0805f6cc");

void staticInit0805f6cc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0805f6cc, name0805f6cc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0805f6cc);
}

void globalInit0805f6cc() __asm__("FUN_0805f730");

void globalInit0805f6cc()
{
    staticInit0805f6cc(1, 0xffff);
}

void globalFini0805f6cc() __asm__("FUN_0805f74c");

void globalFini0805f6cc()
{
    staticInit0805f6cc(0, 0xffff);
}

extern const CHBTraceInfo trace08064ccc __asm__("d_08080a48");
extern const char name08064ccc[] __asm__("s_08079f60");
void staticInit08064ccc(int initialize, int priority) __asm__("FUN_08064ccc");

void staticInit08064ccc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08064ccc, name08064ccc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08064ccc);
}

void globalInit08064ccc() __asm__("FUN_08064d30");

void globalInit08064ccc()
{
    staticInit08064ccc(1, 0xffff);
}

void globalFini08064ccc() __asm__("FUN_08064d4c");

void globalFini08064ccc()
{
    staticInit08064ccc(0, 0xffff);
}

extern const CHBTraceInfo trace08064dd0 __asm__("d_08080a4c");
extern const char name08064dd0[] __asm__("s_08079f7c");
void staticInit08064dd0(int initialize, int priority) __asm__("FUN_08064dd0");

void staticInit08064dd0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08064dd0, name08064dd0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08064dd0);
}

extern const CHBTraceInfo trace08064f48 __asm__("d_08080a54");
extern const char name08064f48[] __asm__("s_08079f9c");
void staticInit08064f48(int initialize, int priority) __asm__("FUN_08064f48");

void staticInit08064f48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08064f48, name08064f48);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08064f48);
}

void globalInit08064f48() __asm__("FUN_08064fac");

void globalInit08064f48()
{
    staticInit08064f48(1, 0xffff);
}

void globalFini08064f48() __asm__("FUN_08064fc8");

void globalFini08064f48()
{
    staticInit08064f48(0, 0xffff);
}

extern const CHBTraceInfo trace08064ff4 __asm__("d_08080a58");
extern const char name08064ff4[] __asm__("s_08079fb4");
void staticInit08064ff4(int initialize, int priority) __asm__("FUN_08064ff4");

void staticInit08064ff4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08064ff4, name08064ff4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08064ff4);
}

void globalInit08064ff4() __asm__("FUN_08065058");

void globalInit08064ff4()
{
    staticInit08064ff4(1, 0xffff);
}

void globalFini08064ff4() __asm__("FUN_08065074");

void globalFini08064ff4()
{
    staticInit08064ff4(0, 0xffff);
}

extern const CHBTraceInfo trace080650b8 __asm__("d_08080a5c");
extern const char name080650b8[] __asm__("s_08079fc8");
void staticInit080650b8(int initialize, int priority) __asm__("FUN_080650b8");

void staticInit080650b8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080650b8, name080650b8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080650b8);
}

void globalInit080650b8() __asm__("FUN_0806511c");

void globalInit080650b8()
{
    staticInit080650b8(1, 0xffff);
}

void globalFini080650b8() __asm__("FUN_08065138");

void globalFini080650b8()
{
    staticInit080650b8(0, 0xffff);
}

extern const CHBTraceInfo trace08065164 __asm__("d_08080a60");
extern const char name08065164[] __asm__("s_08079fd8");
void staticInit08065164(int initialize, int priority) __asm__("FUN_08065164");

void staticInit08065164(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08065164, name08065164);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08065164);
}

extern const CHBTraceInfo trace08065210 __asm__("d_08080a64");
extern const char name08065210[] __asm__("s_08079ff0");
void staticInit08065210(int initialize, int priority) __asm__("FUN_08065210");

void staticInit08065210(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08065210, name08065210);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08065210);
}

void globalInit08065210() __asm__("FUN_08065274");

void globalInit08065210()
{
    staticInit08065210(1, 0xffff);
}

void globalFini08065210() __asm__("FUN_08065290");

void globalFini08065210()
{
    staticInit08065210(0, 0xffff);
}

extern const CHBTraceInfo trace080652bc __asm__("d_08080a68");
extern const char name080652bc[] __asm__("s_0807a00c");
void staticInit080652bc(int initialize, int priority) __asm__("FUN_080652bc");

void staticInit080652bc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace080652bc, name080652bc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace080652bc);
}

void globalInit080652bc() __asm__("FUN_08065320");

void globalInit080652bc()
{
    staticInit080652bc(1, 0xffff);
}

void globalFini080652bc() __asm__("FUN_0806533c");

void globalFini080652bc()
{
    staticInit080652bc(0, 0xffff);
}

extern const CHBTraceInfo trace08069224 __asm__("d_08080b64");
extern const char name08069224[] __asm__("s_0807b2d8");
void staticInit08069224(int initialize, int priority) __asm__("FUN_08069224");

void staticInit08069224(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace08069224, name08069224);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace08069224);
}

void globalInit08069224() __asm__("FUN_08069288");

void globalInit08069224()
{
    staticInit08069224(1, 0xffff);
}

void globalFini08069224() __asm__("FUN_080692a4");

void globalFini08069224()
{
    staticInit08069224(0, 0xffff);
}

extern const CHBTraceInfo trace0807342c __asm__("d_08080d4c");
extern const char name0807342c[] __asm__("s_0807de70");
void staticInit0807342c(int initialize, int priority) __asm__("FUN_0807342c");

void staticInit0807342c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&trace0807342c, name0807342c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventInfoFini(&trace0807342c);
}

void globalInit0807342c() __asm__("FUN_08073490");

void globalInit0807342c()
{
    staticInit0807342c(1, 0xffff);
}

void globalFini0807342c() __asm__("FUN_080734ac");

void globalFini0807342c()
{
    staticInit0807342c(0, 0xffff);
}
