/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE08525370A __asm__("d_09cdf638");
extern const CHBTraceInfo traceE08525370B __asm__("d_09cdf62c");
extern const char nameE08525370[] __asm__("s_0954f0e0");
extern char creatorE08525370[] __asm__("FUN_085252f8");
void staticInitE08525370(int initialize, int priority) __asm__("FUN_08525370");

void staticInitE08525370(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08525370A, nameE08525370);
    if (int c = g)
        eventCreatorInit(&traceE08525370B, nameE08525370, creatorE08525370);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08525370B);
    if (int c = g)
        eventInfoFini(&traceE08525370A);
}

extern const CHBTraceInfo traceE08525588A __asm__("d_09cdf648");
extern const CHBTraceInfo traceE08525588B __asm__("d_09cdf63c");
extern const char nameE08525588[] __asm__("s_0954f12c");
extern char creatorE08525588[] __asm__("FUN_08525550");
void staticInitE08525588(int initialize, int priority) __asm__("FUN_08525588");

void staticInitE08525588(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08525588A, nameE08525588);
    if (int c = g)
        eventCreatorInit(&traceE08525588B, nameE08525588, creatorE08525588);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08525588B);
    if (int c = g)
        eventInfoFini(&traceE08525588A);
}

extern const CHBTraceInfo traceE08526bd4A __asm__("d_09cdf660");
extern const CHBTraceInfo traceE08526bd4B __asm__("d_09cdf654");
extern const char nameE08526bd4[] __asm__("s_0954f228");
extern char creatorE08526bd4[] __asm__("FUN_08526b5c");
void staticInitE08526bd4(int initialize, int priority) __asm__("FUN_08526bd4");

void staticInitE08526bd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08526bd4A, nameE08526bd4);
    if (int c = g)
        eventCreatorInit(&traceE08526bd4B, nameE08526bd4, creatorE08526bd4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08526bd4B);
    if (int c = g)
        eventInfoFini(&traceE08526bd4A);
}

extern const CHBTraceInfo traceE08527064A __asm__("d_09cdf670");
extern const CHBTraceInfo traceE08527064B __asm__("d_09cdf664");
extern const char nameE08527064[] __asm__("s_0954f278");
extern char creatorE08527064[] __asm__("FUN_0852702c");
void staticInitE08527064(int initialize, int priority) __asm__("FUN_08527064");

void staticInitE08527064(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08527064A, nameE08527064);
    if (int c = g)
        eventCreatorInit(&traceE08527064B, nameE08527064, creatorE08527064);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08527064B);
    if (int c = g)
        eventInfoFini(&traceE08527064A);
}

extern const CHBTraceInfo traceE08528434A __asm__("d_09cdf6b0");
extern const CHBTraceInfo traceE08528434B __asm__("d_09cdf6a4");
extern const char nameE08528434[] __asm__("s_0954f424");
extern char creatorE08528434[] __asm__("FUN_085283bc");
void staticInitE08528434(int initialize, int priority) __asm__("FUN_08528434");

void staticInitE08528434(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08528434A, nameE08528434);
    if (int c = g)
        eventCreatorInit(&traceE08528434B, nameE08528434, creatorE08528434);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08528434B);
    if (int c = g)
        eventInfoFini(&traceE08528434A);
}

extern const CHBTraceInfo traceE085287c4A __asm__("d_09cdf6c0");
extern const CHBTraceInfo traceE085287c4B __asm__("d_09cdf6b4");
extern const char nameE085287c4[] __asm__("s_0954f474");
extern char creatorE085287c4[] __asm__("FUN_0852878c");
void staticInitE085287c4(int initialize, int priority) __asm__("FUN_085287c4");

void staticInitE085287c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085287c4A, nameE085287c4);
    if (int c = g)
        eventCreatorInit(&traceE085287c4B, nameE085287c4, creatorE085287c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085287c4B);
    if (int c = g)
        eventInfoFini(&traceE085287c4A);
}

extern const CHBTraceInfo traceE0852a36cA __asm__("d_09cdf700");
extern const CHBTraceInfo traceE0852a36cB __asm__("d_09cdf6f4");
extern const char nameE0852a36c[] __asm__("s_0954f6b0");
extern char creatorE0852a36c[] __asm__("FUN_0852a2f4");
void staticInitE0852a36c(int initialize, int priority) __asm__("FUN_0852a36c");

void staticInitE0852a36c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0852a36cA, nameE0852a36c);
    if (int c = g)
        eventCreatorInit(&traceE0852a36cB, nameE0852a36c, creatorE0852a36c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0852a36cB);
    if (int c = g)
        eventInfoFini(&traceE0852a36cA);
}

extern const CHBTraceInfo traceE0852a76cA __asm__("d_09cdf710");
extern const CHBTraceInfo traceE0852a76cB __asm__("d_09cdf704");
extern const char nameE0852a76c[] __asm__("s_0954f6f8");
extern char creatorE0852a76c[] __asm__("FUN_0852a734");
void staticInitE0852a76c(int initialize, int priority) __asm__("FUN_0852a76c");

void staticInitE0852a76c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0852a76cA, nameE0852a76c);
    if (int c = g)
        eventCreatorInit(&traceE0852a76cB, nameE0852a76c, creatorE0852a76c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0852a76cB);
    if (int c = g)
        eventInfoFini(&traceE0852a76cA);
}

extern const CHBTraceInfo traceE08555468A __asm__("d_09ce00f4");
extern const CHBTraceInfo traceE08555468B __asm__("d_09ce00e8");
extern const char nameE08555468[] __asm__("s_0955b29c");
extern char creatorE08555468[] __asm__("FUN_085553f0");
void staticInitE08555468(int initialize, int priority) __asm__("FUN_08555468");

void staticInitE08555468(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08555468A, nameE08555468);
    if (int c = g)
        eventCreatorInit(&traceE08555468B, nameE08555468, creatorE08555468);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08555468B);
    if (int c = g)
        eventInfoFini(&traceE08555468A);
}

extern const CHBTraceInfo traceE085558a0A __asm__("d_09ce0104");
extern const CHBTraceInfo traceE085558a0B __asm__("d_09ce00f8");
extern const char nameE085558a0[] __asm__("s_0955b2e0");
extern char creatorE085558a0[] __asm__("FUN_08555868");
void staticInitE085558a0(int initialize, int priority) __asm__("FUN_085558a0");

void staticInitE085558a0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085558a0A, nameE085558a0);
    if (int c = g)
        eventCreatorInit(&traceE085558a0B, nameE085558a0, creatorE085558a0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085558a0B);
    if (int c = g)
        eventInfoFini(&traceE085558a0A);
}

extern const CHBTraceInfo traceE085f22e0A __asm__("d_09ce27ec");
extern const CHBTraceInfo traceE085f22e0B __asm__("d_09ce27e0");
extern const char nameE085f22e0[] __asm__("s_0959a168");
extern char creatorE085f22e0[] __asm__("FUN_085f2268");
void staticInitE085f22e0(int initialize, int priority) __asm__("FUN_085f22e0");

void staticInitE085f22e0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f22e0A, nameE085f22e0);
    if (int c = g)
        eventCreatorInit(&traceE085f22e0B, nameE085f22e0, creatorE085f22e0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f22e0B);
    if (int c = g)
        eventInfoFini(&traceE085f22e0A);
}

extern const CHBTraceInfo traceE085f2590A __asm__("d_09ce27fc");
extern const CHBTraceInfo traceE085f2590B __asm__("d_09ce27f0");
extern const char nameE085f2590[] __asm__("s_0959a1b0");
extern char creatorE085f2590[] __asm__("FUN_085f2558");
void staticInitE085f2590(int initialize, int priority) __asm__("FUN_085f2590");

void staticInitE085f2590(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f2590A, nameE085f2590);
    if (int c = g)
        eventCreatorInit(&traceE085f2590B, nameE085f2590, creatorE085f2590);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f2590B);
    if (int c = g)
        eventInfoFini(&traceE085f2590A);
}

extern const CHBTraceInfo traceE085f2bd4A __asm__("d_09ce2814");
extern const CHBTraceInfo traceE085f2bd4B __asm__("d_09ce2808");
extern const char nameE085f2bd4[] __asm__("s_0959a23c");
extern char creatorE085f2bd4[] __asm__("FUN_085f2b5c");
void staticInitE085f2bd4(int initialize, int priority) __asm__("FUN_085f2bd4");

void staticInitE085f2bd4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f2bd4A, nameE085f2bd4);
    if (int c = g)
        eventCreatorInit(&traceE085f2bd4B, nameE085f2bd4, creatorE085f2bd4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f2bd4B);
    if (int c = g)
        eventInfoFini(&traceE085f2bd4A);
}

extern const CHBTraceInfo traceE085f2dc8A __asm__("d_09ce2824");
extern const CHBTraceInfo traceE085f2dc8B __asm__("d_09ce2818");
extern const char nameE085f2dc8[] __asm__("s_0959a280");
extern char creatorE085f2dc8[] __asm__("FUN_085f2d90");
void staticInitE085f2dc8(int initialize, int priority) __asm__("FUN_085f2dc8");

void staticInitE085f2dc8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f2dc8A, nameE085f2dc8);
    if (int c = g)
        eventCreatorInit(&traceE085f2dc8B, nameE085f2dc8, creatorE085f2dc8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f2dc8B);
    if (int c = g)
        eventInfoFini(&traceE085f2dc8A);
}

extern const CHBTraceInfo traceE085f41d8A __asm__("d_09ce2864");
extern const CHBTraceInfo traceE085f41d8B __asm__("d_09ce2858");
extern const char nameE085f41d8[] __asm__("s_0959a400");
extern char creatorE085f41d8[] __asm__("FUN_085f4160");
void staticInitE085f41d8(int initialize, int priority) __asm__("FUN_085f41d8");

void staticInitE085f41d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f41d8A, nameE085f41d8);
    if (int c = g)
        eventCreatorInit(&traceE085f41d8B, nameE085f41d8, creatorE085f41d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f41d8B);
    if (int c = g)
        eventInfoFini(&traceE085f41d8A);
}

extern const CHBTraceInfo traceE085f43f0A __asm__("d_09ce2874");
extern const CHBTraceInfo traceE085f43f0B __asm__("d_09ce2868");
extern const char nameE085f43f0[] __asm__("s_0959a444");
extern char creatorE085f43f0[] __asm__("FUN_085f43b8");
void staticInitE085f43f0(int initialize, int priority) __asm__("FUN_085f43f0");

void staticInitE085f43f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f43f0A, nameE085f43f0);
    if (int c = g)
        eventCreatorInit(&traceE085f43f0B, nameE085f43f0, creatorE085f43f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f43f0B);
    if (int c = g)
        eventInfoFini(&traceE085f43f0A);
}

extern const CHBTraceInfo traceE085f6834A __asm__("d_09ce28b4");
extern const CHBTraceInfo traceE085f6834B __asm__("d_09ce28a8");
extern const char nameE085f6834[] __asm__("s_0959a754");
extern char creatorE085f6834[] __asm__("FUN_085f67bc");
void staticInitE085f6834(int initialize, int priority) __asm__("FUN_085f6834");

void staticInitE085f6834(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f6834A, nameE085f6834);
    if (int c = g)
        eventCreatorInit(&traceE085f6834B, nameE085f6834, creatorE085f6834);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f6834B);
    if (int c = g)
        eventInfoFini(&traceE085f6834A);
}

extern const CHBTraceInfo traceE085f6e30A __asm__("d_09ce28c4");
extern const CHBTraceInfo traceE085f6e30B __asm__("d_09ce28b8");
extern const char nameE085f6e30[] __asm__("s_0959a7c4");
extern char creatorE085f6e30[] __asm__("FUN_085f6df8");
void staticInitE085f6e30(int initialize, int priority) __asm__("FUN_085f6e30");

void staticInitE085f6e30(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f6e30A, nameE085f6e30);
    if (int c = g)
        eventCreatorInit(&traceE085f6e30B, nameE085f6e30, creatorE085f6e30);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f6e30B);
    if (int c = g)
        eventInfoFini(&traceE085f6e30A);
}

extern const CHBTraceInfo traceE085f93d4A __asm__("d_09ce28dc");
extern const CHBTraceInfo traceE085f93d4B __asm__("d_09ce28d0");
extern const char nameE085f93d4[] __asm__("s_0959a8ac");
extern char creatorE085f93d4[] __asm__("FUN_085f9248");
void staticInitE085f93d4(int initialize, int priority) __asm__("FUN_085f93d4");

void staticInitE085f93d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f93d4A, nameE085f93d4);
    if (int c = g)
        eventCreatorInit(&traceE085f93d4B, nameE085f93d4, creatorE085f93d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f93d4B);
    if (int c = g)
        eventInfoFini(&traceE085f93d4A);
}

extern const CHBTraceInfo traceE085f96e4A __asm__("d_09ce28ec");
extern const CHBTraceInfo traceE085f96e4B __asm__("d_09ce28e0");
extern const char nameE085f96e4[] __asm__("s_0959a8f8");
extern char creatorE085f96e4[] __asm__("FUN_085f96ac");
void staticInitE085f96e4(int initialize, int priority) __asm__("FUN_085f96e4");

void staticInitE085f96e4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085f96e4A, nameE085f96e4);
    if (int c = g)
        eventCreatorInit(&traceE085f96e4B, nameE085f96e4, creatorE085f96e4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085f96e4B);
    if (int c = g)
        eventInfoFini(&traceE085f96e4A);
}

extern const CHBTraceInfo traceE085fa7b4A __asm__("d_09ce2904");
extern const CHBTraceInfo traceE085fa7b4B __asm__("d_09ce28f8");
extern const char nameE085fa7b4[] __asm__("s_0959a9c8");
extern char creatorE085fa7b4[] __asm__("FUN_085fa6ac");
void staticInitE085fa7b4(int initialize, int priority) __asm__("FUN_085fa7b4");

void staticInitE085fa7b4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085fa7b4A, nameE085fa7b4);
    if (int c = g)
        eventCreatorInit(&traceE085fa7b4B, nameE085fa7b4, creatorE085fa7b4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085fa7b4B);
    if (int c = g)
        eventInfoFini(&traceE085fa7b4A);
}

extern const CHBTraceInfo traceE085faaccA __asm__("d_09ce2914");
extern const CHBTraceInfo traceE085faaccB __asm__("d_09ce2908");
extern const char nameE085faacc[] __asm__("s_0959aa14");
extern char creatorE085faacc[] __asm__("FUN_085faa94");
void staticInitE085faacc(int initialize, int priority) __asm__("FUN_085faacc");

void staticInitE085faacc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE085faaccA, nameE085faacc);
    if (int c = g)
        eventCreatorInit(&traceE085faaccB, nameE085faacc, creatorE085faacc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE085faaccB);
    if (int c = g)
        eventInfoFini(&traceE085faaccA);
}

