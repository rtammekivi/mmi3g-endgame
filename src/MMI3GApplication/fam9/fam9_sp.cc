/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

extern const CHBTraceInfo traceE0844b1fcA __asm__("d_09cdc3b4");
extern const CHBTraceInfo traceE0844b1fcB __asm__("d_09cdc3a8");
extern const char nameE0844b1fc[] __asm__("s_0951b800");
extern char creatorE0844b1fc[] __asm__("FUN_0844b184");
void staticInitE0844b1fc(int initialize, int priority) __asm__("FUN_0844b1fc");

void staticInitE0844b1fc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0844b1fcA, nameE0844b1fc);
    if (int c = g)
        eventCreatorInit(&traceE0844b1fcB, nameE0844b1fc, creatorE0844b1fc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0844b1fcB);
    if (int c = g)
        eventInfoFini(&traceE0844b1fcA);
}

extern const CHBTraceInfo traceE0844b540A __asm__("d_09cdc3c4");
extern const CHBTraceInfo traceE0844b540B __asm__("d_09cdc3b8");
extern const char nameE0844b540[] __asm__("s_0951b84c");
extern char creatorE0844b540[] __asm__("FUN_0844b508");
void staticInitE0844b540(int initialize, int priority) __asm__("FUN_0844b540");

void staticInitE0844b540(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0844b540A, nameE0844b540);
    if (int c = g)
        eventCreatorInit(&traceE0844b540B, nameE0844b540, creatorE0844b540);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0844b540B);
    if (int c = g)
        eventInfoFini(&traceE0844b540A);
}

extern const CHBTraceInfo traceE0844e084A __asm__("d_09cdc404");
extern const CHBTraceInfo traceE0844e084B __asm__("d_09cdc3f8");
extern const char nameE0844e084[] __asm__("s_0951ba4c");
extern char creatorE0844e084[] __asm__("FUN_0844dee8");
void staticInitE0844e084(int initialize, int priority) __asm__("FUN_0844e084");

void staticInitE0844e084(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0844e084A, nameE0844e084);
    if (int c = g)
        eventCreatorInit(&traceE0844e084B, nameE0844e084, creatorE0844e084);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0844e084B);
    if (int c = g)
        eventInfoFini(&traceE0844e084A);
}

extern const CHBTraceInfo traceE0844e3c4A __asm__("d_09cdc414");
extern const CHBTraceInfo traceE0844e3c4B __asm__("d_09cdc408");
extern const char nameE0844e3c4[] __asm__("s_0951ba90");
extern char creatorE0844e3c4[] __asm__("FUN_0844e38c");
void staticInitE0844e3c4(int initialize, int priority) __asm__("FUN_0844e3c4");

void staticInitE0844e3c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0844e3c4A, nameE0844e3c4);
    if (int c = g)
        eventCreatorInit(&traceE0844e3c4B, nameE0844e3c4, creatorE0844e3c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0844e3c4B);
    if (int c = g)
        eventInfoFini(&traceE0844e3c4A);
}

extern const CHBTraceInfo traceE0844f33cA __asm__("d_09cdc454");
extern const CHBTraceInfo traceE0844f33cB __asm__("d_09cdc448");
extern const char nameE0844f33c[] __asm__("s_0951bbfc");
extern char creatorE0844f33c[] __asm__("FUN_0844f2c4");
void staticInitE0844f33c(int initialize, int priority) __asm__("FUN_0844f33c");

void staticInitE0844f33c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0844f33cA, nameE0844f33c);
    if (int c = g)
        eventCreatorInit(&traceE0844f33cB, nameE0844f33c, creatorE0844f33c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0844f33cB);
    if (int c = g)
        eventInfoFini(&traceE0844f33cA);
}

extern const CHBTraceInfo traceE0844f710A __asm__("d_09cdc464");
extern const CHBTraceInfo traceE0844f710B __asm__("d_09cdc458");
extern const char nameE0844f710[] __asm__("s_0951bc44");
extern char creatorE0844f710[] __asm__("FUN_0844f6d8");
void staticInitE0844f710(int initialize, int priority) __asm__("FUN_0844f710");

void staticInitE0844f710(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0844f710A, nameE0844f710);
    if (int c = g)
        eventCreatorInit(&traceE0844f710B, nameE0844f710, creatorE0844f710);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0844f710B);
    if (int c = g)
        eventInfoFini(&traceE0844f710A);
}

extern const CHBTraceInfo traceE0845222cA __asm__("d_09cdc4a4");
extern const CHBTraceInfo traceE0845222cB __asm__("d_09cdc498");
extern const char nameE0845222c[] __asm__("s_0951bf44");
extern char creatorE0845222c[] __asm__("FUN_084521b4");
void staticInitE0845222c(int initialize, int priority) __asm__("FUN_0845222c");

void staticInitE0845222c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845222cA, nameE0845222c);
    if (int c = g)
        eventCreatorInit(&traceE0845222cB, nameE0845222c, creatorE0845222c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845222cB);
    if (int c = g)
        eventInfoFini(&traceE0845222cA);
}

extern const CHBTraceInfo traceE08452758A __asm__("d_09cdc4b4");
extern const CHBTraceInfo traceE08452758B __asm__("d_09cdc4a8");
extern const char nameE08452758[] __asm__("s_0951bf98");
extern char creatorE08452758[] __asm__("FUN_08452720");
void staticInitE08452758(int initialize, int priority) __asm__("FUN_08452758");

void staticInitE08452758(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08452758A, nameE08452758);
    if (int c = g)
        eventCreatorInit(&traceE08452758B, nameE08452758, creatorE08452758);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08452758B);
    if (int c = g)
        eventInfoFini(&traceE08452758A);
}

extern const CHBTraceInfo traceE08453440A __asm__("d_09cdc4f4");
extern const CHBTraceInfo traceE08453440B __asm__("d_09cdc4e8");
extern const char nameE08453440[] __asm__("s_0951c0d8");
extern char creatorE08453440[] __asm__("FUN_084533c8");
void staticInitE08453440(int initialize, int priority) __asm__("FUN_08453440");

void staticInitE08453440(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08453440A, nameE08453440);
    if (int c = g)
        eventCreatorInit(&traceE08453440B, nameE08453440, creatorE08453440);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08453440B);
    if (int c = g)
        eventInfoFini(&traceE08453440A);
}

extern const CHBTraceInfo traceE0845372cA __asm__("d_09cdc504");
extern const CHBTraceInfo traceE0845372cB __asm__("d_09cdc4f8");
extern const char nameE0845372c[] __asm__("s_0951c120");
extern char creatorE0845372c[] __asm__("FUN_084536f4");
void staticInitE0845372c(int initialize, int priority) __asm__("FUN_0845372c");

void staticInitE0845372c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845372cA, nameE0845372c);
    if (int c = g)
        eventCreatorInit(&traceE0845372cB, nameE0845372c, creatorE0845372c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845372cB);
    if (int c = g)
        eventInfoFini(&traceE0845372cA);
}

extern const CHBTraceInfo traceE084551dcA __asm__("d_09cdc544");
extern const CHBTraceInfo traceE084551dcB __asm__("d_09cdc538");
extern const char nameE084551dc[] __asm__("s_0951c334");
extern char creatorE084551dc[] __asm__("FUN_084550ac");
void staticInitE084551dc(int initialize, int priority) __asm__("FUN_084551dc");

void staticInitE084551dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084551dcA, nameE084551dc);
    if (int c = g)
        eventCreatorInit(&traceE084551dcB, nameE084551dc, creatorE084551dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084551dcB);
    if (int c = g)
        eventInfoFini(&traceE084551dcA);
}

extern const CHBTraceInfo traceE0845559cA __asm__("d_09cdc554");
extern const CHBTraceInfo traceE0845559cB __asm__("d_09cdc548");
extern const char nameE0845559c[] __asm__("s_0951c37c");
extern char creatorE0845559c[] __asm__("FUN_08455564");
void staticInitE0845559c(int initialize, int priority) __asm__("FUN_0845559c");

void staticInitE0845559c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845559cA, nameE0845559c);
    if (int c = g)
        eventCreatorInit(&traceE0845559cB, nameE0845559c, creatorE0845559c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845559cB);
    if (int c = g)
        eventInfoFini(&traceE0845559cA);
}

extern const CHBTraceInfo traceE08456dc4A __asm__("d_09cdc594");
extern const CHBTraceInfo traceE08456dc4B __asm__("d_09cdc588");
extern const char nameE08456dc4[] __asm__("s_0951c500");
extern char creatorE08456dc4[] __asm__("FUN_08456d4c");
void staticInitE08456dc4(int initialize, int priority) __asm__("FUN_08456dc4");

void staticInitE08456dc4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08456dc4A, nameE08456dc4);
    if (int c = g)
        eventCreatorInit(&traceE08456dc4B, nameE08456dc4, creatorE08456dc4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08456dc4B);
    if (int c = g)
        eventInfoFini(&traceE08456dc4A);
}

extern const CHBTraceInfo traceE084571d8A __asm__("d_09cdc5a4");
extern const CHBTraceInfo traceE084571d8B __asm__("d_09cdc598");
extern const char nameE084571d8[] __asm__("s_0951c544");
extern char creatorE084571d8[] __asm__("FUN_084571a0");
void staticInitE084571d8(int initialize, int priority) __asm__("FUN_084571d8");

void staticInitE084571d8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084571d8A, nameE084571d8);
    if (int c = g)
        eventCreatorInit(&traceE084571d8B, nameE084571d8, creatorE084571d8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084571d8B);
    if (int c = g)
        eventInfoFini(&traceE084571d8A);
}

extern const CHBTraceInfo traceE0845a794A __asm__("d_09cdc5e4");
extern const CHBTraceInfo traceE0845a794B __asm__("d_09cdc5d8");
extern const char nameE0845a794[] __asm__("s_0951c784");
extern char creatorE0845a794[] __asm__("FUN_0845a75c");
void staticInitE0845a794(int initialize, int priority) __asm__("FUN_0845a794");

void staticInitE0845a794(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845a794A, nameE0845a794);
    if (int c = g)
        eventCreatorInit(&traceE0845a794B, nameE0845a794, creatorE0845a794);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845a794B);
    if (int c = g)
        eventInfoFini(&traceE0845a794A);
}

extern const CHBTraceInfo traceE0845aba8A __asm__("d_09cdc5f4");
extern const CHBTraceInfo traceE0845aba8B __asm__("d_09cdc5e8");
extern const char nameE0845aba8[] __asm__("s_0951c7c8");
extern char creatorE0845aba8[] __asm__("FUN_0845ab70");
void staticInitE0845aba8(int initialize, int priority) __asm__("FUN_0845aba8");

void staticInitE0845aba8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845aba8A, nameE0845aba8);
    if (int c = g)
        eventCreatorInit(&traceE0845aba8B, nameE0845aba8, creatorE0845aba8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845aba8B);
    if (int c = g)
        eventInfoFini(&traceE0845aba8A);
}

extern const CHBTraceInfo traceE0845d640A __asm__("d_09cdc634");
extern const CHBTraceInfo traceE0845d640B __asm__("d_09cdc628");
extern const char nameE0845d640[] __asm__("s_0951ca00");
extern char creatorE0845d640[] __asm__("FUN_0845d5c8");
void staticInitE0845d640(int initialize, int priority) __asm__("FUN_0845d640");

void staticInitE0845d640(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845d640A, nameE0845d640);
    if (int c = g)
        eventCreatorInit(&traceE0845d640B, nameE0845d640, creatorE0845d640);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845d640B);
    if (int c = g)
        eventInfoFini(&traceE0845d640A);
}

extern const CHBTraceInfo traceE0845e080A __asm__("d_09cdc644");
extern const CHBTraceInfo traceE0845e080B __asm__("d_09cdc638");
extern const char nameE0845e080[] __asm__("s_0951ca5c");
extern char creatorE0845e080[] __asm__("FUN_0845e048");
void staticInitE0845e080(int initialize, int priority) __asm__("FUN_0845e080");

void staticInitE0845e080(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845e080A, nameE0845e080);
    if (int c = g)
        eventCreatorInit(&traceE0845e080B, nameE0845e080, creatorE0845e080);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845e080B);
    if (int c = g)
        eventInfoFini(&traceE0845e080A);
}

extern const CHBTraceInfo traceE0845f6d4A __asm__("d_09cdc684");
extern const CHBTraceInfo traceE0845f6d4B __asm__("d_09cdc678");
extern const char nameE0845f6d4[] __asm__("s_0951cc00");
extern char creatorE0845f6d4[] __asm__("FUN_0845f65c");
void staticInitE0845f6d4(int initialize, int priority) __asm__("FUN_0845f6d4");

void staticInitE0845f6d4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845f6d4A, nameE0845f6d4);
    if (int c = g)
        eventCreatorInit(&traceE0845f6d4B, nameE0845f6d4, creatorE0845f6d4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845f6d4B);
    if (int c = g)
        eventInfoFini(&traceE0845f6d4A);
}

extern const CHBTraceInfo traceE0845fa24A __asm__("d_09cdc694");
extern const CHBTraceInfo traceE0845fa24B __asm__("d_09cdc688");
extern const char nameE0845fa24[] __asm__("s_0951cc48");
extern char creatorE0845fa24[] __asm__("FUN_0845f9ec");
void staticInitE0845fa24(int initialize, int priority) __asm__("FUN_0845fa24");

void staticInitE0845fa24(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0845fa24A, nameE0845fa24);
    if (int c = g)
        eventCreatorInit(&traceE0845fa24B, nameE0845fa24, creatorE0845fa24);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0845fa24B);
    if (int c = g)
        eventInfoFini(&traceE0845fa24A);
}

extern const CHBTraceInfo traceE08464100A __asm__("d_09cdc6d4");
extern const CHBTraceInfo traceE08464100B __asm__("d_09cdc6c8");
extern const char nameE08464100[] __asm__("s_0951cf80");
extern char creatorE08464100[] __asm__("FUN_08463e88");
void staticInitE08464100(int initialize, int priority) __asm__("FUN_08464100");

void staticInitE08464100(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08464100A, nameE08464100);
    if (int c = g)
        eventCreatorInit(&traceE08464100B, nameE08464100, creatorE08464100);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08464100B);
    if (int c = g)
        eventInfoFini(&traceE08464100A);
}

extern const CHBTraceInfo traceE0846479cA __asm__("d_09cdc6e4");
extern const CHBTraceInfo traceE0846479cB __asm__("d_09cdc6d8");
extern const char nameE0846479c[] __asm__("s_0951cfc8");
extern char creatorE0846479c[] __asm__("FUN_08464764");
void staticInitE0846479c(int initialize, int priority) __asm__("FUN_0846479c");

void staticInitE0846479c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0846479cA, nameE0846479c);
    if (int c = g)
        eventCreatorInit(&traceE0846479cB, nameE0846479c, creatorE0846479c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0846479cB);
    if (int c = g)
        eventInfoFini(&traceE0846479cA);
}

extern const CHBTraceInfo traceE08467204A __asm__("d_09cdc724");
extern const CHBTraceInfo traceE08467204B __asm__("d_09cdc718");
extern const char nameE08467204[] __asm__("s_0951d204");
extern char creatorE08467204[] __asm__("FUN_084671cc");
void staticInitE08467204(int initialize, int priority) __asm__("FUN_08467204");

void staticInitE08467204(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08467204A, nameE08467204);
    if (int c = g)
        eventCreatorInit(&traceE08467204B, nameE08467204, creatorE08467204);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08467204B);
    if (int c = g)
        eventInfoFini(&traceE08467204A);
}

extern const CHBTraceInfo traceE0846772cA __asm__("d_09cdc734");
extern const CHBTraceInfo traceE0846772cB __asm__("d_09cdc728");
extern const char nameE0846772c[] __asm__("s_0951d258");
extern char creatorE0846772c[] __asm__("FUN_084676f4");
void staticInitE0846772c(int initialize, int priority) __asm__("FUN_0846772c");

void staticInitE0846772c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0846772cA, nameE0846772c);
    if (int c = g)
        eventCreatorInit(&traceE0846772cB, nameE0846772c, creatorE0846772c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0846772cB);
    if (int c = g)
        eventInfoFini(&traceE0846772cA);
}

extern const CHBTraceInfo traceE08469840A __asm__("d_09cdc784");
extern const CHBTraceInfo traceE08469840B __asm__("d_09cdc778");
extern const char nameE08469840[] __asm__("s_0951d494");
extern char creatorE08469840[] __asm__("FUN_084696fc");
void staticInitE08469840(int initialize, int priority) __asm__("FUN_08469840");

void staticInitE08469840(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08469840A, nameE08469840);
    if (int c = g)
        eventCreatorInit(&traceE08469840B, nameE08469840, creatorE08469840);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08469840B);
    if (int c = g)
        eventInfoFini(&traceE08469840A);
}

extern const CHBTraceInfo traceE08469a34A __asm__("d_09cdc794");
extern const CHBTraceInfo traceE08469a34B __asm__("d_09cdc788");
extern const char nameE08469a34[] __asm__("s_0951d4e0");
extern char creatorE08469a34[] __asm__("FUN_084699fc");
void staticInitE08469a34(int initialize, int priority) __asm__("FUN_08469a34");

void staticInitE08469a34(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08469a34A, nameE08469a34);
    if (int c = g)
        eventCreatorInit(&traceE08469a34B, nameE08469a34, creatorE08469a34);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08469a34B);
    if (int c = g)
        eventInfoFini(&traceE08469a34A);
}

extern const CHBTraceInfo traceE0846a7d0A __asm__("d_09cdc7ac");
extern const CHBTraceInfo traceE0846a7d0B __asm__("d_09cdc7a0");
extern const char nameE0846a7d0[] __asm__("s_0951d598");
extern char creatorE0846a7d0[] __asm__("FUN_0846a798");
void staticInitE0846a7d0(int initialize, int priority) __asm__("FUN_0846a7d0");

void staticInitE0846a7d0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0846a7d0A, nameE0846a7d0);
    if (int c = g)
        eventCreatorInit(&traceE0846a7d0B, nameE0846a7d0, creatorE0846a7d0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0846a7d0B);
    if (int c = g)
        eventInfoFini(&traceE0846a7d0A);
}

extern const CHBTraceInfo traceE0846a9c4A __asm__("d_09cdc7bc");
extern const CHBTraceInfo traceE0846a9c4B __asm__("d_09cdc7b0");
extern const char nameE0846a9c4[] __asm__("s_0951d5e4");
extern char creatorE0846a9c4[] __asm__("FUN_0846a98c");
void staticInitE0846a9c4(int initialize, int priority) __asm__("FUN_0846a9c4");

void staticInitE0846a9c4(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0846a9c4A, nameE0846a9c4);
    if (int c = g)
        eventCreatorInit(&traceE0846a9c4B, nameE0846a9c4, creatorE0846a9c4);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0846a9c4B);
    if (int c = g)
        eventInfoFini(&traceE0846a9c4A);
}

extern const CHBTraceInfo traceE0846b5e8A __asm__("d_09cdc7d4");
extern const CHBTraceInfo traceE0846b5e8B __asm__("d_09cdc7c8");
extern const char nameE0846b5e8[] __asm__("s_0951d6a4");
extern char creatorE0846b5e8[] __asm__("FUN_0846b534");
void staticInitE0846b5e8(int initialize, int priority) __asm__("FUN_0846b5e8");

void staticInitE0846b5e8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0846b5e8A, nameE0846b5e8);
    if (int c = g)
        eventCreatorInit(&traceE0846b5e8B, nameE0846b5e8, creatorE0846b5e8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0846b5e8B);
    if (int c = g)
        eventInfoFini(&traceE0846b5e8A);
}

extern const CHBTraceInfo traceE0846b7dcA __asm__("d_09cdc7e4");
extern const CHBTraceInfo traceE0846b7dcB __asm__("d_09cdc7d8");
extern const char nameE0846b7dc[] __asm__("s_0951d6ec");
extern char creatorE0846b7dc[] __asm__("FUN_0846b7a4");
void staticInitE0846b7dc(int initialize, int priority) __asm__("FUN_0846b7dc");

void staticInitE0846b7dc(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0846b7dcA, nameE0846b7dc);
    if (int c = g)
        eventCreatorInit(&traceE0846b7dcB, nameE0846b7dc, creatorE0846b7dc);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0846b7dcB);
    if (int c = g)
        eventInfoFini(&traceE0846b7dcA);
}

extern const CHBTraceInfo traceE08471e1cA __asm__("d_09cdc824");
extern const CHBTraceInfo traceE08471e1cB __asm__("d_09cdc818");
extern const char nameE08471e1c[] __asm__("s_0951da74");
extern char creatorE08471e1c[] __asm__("FUN_08471de4");
void staticInitE08471e1c(int initialize, int priority) __asm__("FUN_08471e1c");

void staticInitE08471e1c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08471e1cA, nameE08471e1c);
    if (int c = g)
        eventCreatorInit(&traceE08471e1cB, nameE08471e1c, creatorE08471e1c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08471e1cB);
    if (int c = g)
        eventInfoFini(&traceE08471e1cA);
}

extern const CHBTraceInfo traceE08472768A __asm__("d_09cdc834");
extern const CHBTraceInfo traceE08472768B __asm__("d_09cdc828");
extern const char nameE08472768[] __asm__("s_0951dabc");
extern char creatorE08472768[] __asm__("FUN_08472730");
void staticInitE08472768(int initialize, int priority) __asm__("FUN_08472768");

void staticInitE08472768(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08472768A, nameE08472768);
    if (int c = g)
        eventCreatorInit(&traceE08472768B, nameE08472768, creatorE08472768);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08472768B);
    if (int c = g)
        eventInfoFini(&traceE08472768A);
}

extern const CHBTraceInfo traceE08473494A __asm__("d_09cdc870");
extern const CHBTraceInfo traceE08473494B __asm__("d_09cdc864");
extern const char nameE08473494[] __asm__("s_0951dbf4");
extern char creatorE08473494[] __asm__("FUN_0847341c");
void staticInitE08473494(int initialize, int priority) __asm__("FUN_08473494");

void staticInitE08473494(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE08473494A, nameE08473494);
    if (int c = g)
        eventCreatorInit(&traceE08473494B, nameE08473494, creatorE08473494);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE08473494B);
    if (int c = g)
        eventInfoFini(&traceE08473494A);
}

extern const CHBTraceInfo traceE084737acA __asm__("d_09cdc880");
extern const CHBTraceInfo traceE084737acB __asm__("d_09cdc874");
extern const char nameE084737ac[] __asm__("s_0951dc44");
extern char creatorE084737ac[] __asm__("FUN_08473774");
void staticInitE084737ac(int initialize, int priority) __asm__("FUN_084737ac");

void staticInitE084737ac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084737acA, nameE084737ac);
    if (int c = g)
        eventCreatorInit(&traceE084737acB, nameE084737ac, creatorE084737ac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084737acB);
    if (int c = g)
        eventInfoFini(&traceE084737acA);
}

extern const CHBTraceInfo traceE0847a100A __asm__("d_09cdc8c0");
extern const CHBTraceInfo traceE0847a100B __asm__("d_09cdc8b4");
extern const char nameE0847a100[] __asm__("s_0951df98");
extern char creatorE0847a100[] __asm__("FUN_08479e60");
void staticInitE0847a100(int initialize, int priority) __asm__("FUN_0847a100");

void staticInitE0847a100(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0847a100A, nameE0847a100);
    if (int c = g)
        eventCreatorInit(&traceE0847a100B, nameE0847a100, creatorE0847a100);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0847a100B);
    if (int c = g)
        eventInfoFini(&traceE0847a100A);
}

extern const CHBTraceInfo traceE0847a684A __asm__("d_09cdc8d0");
extern const CHBTraceInfo traceE0847a684B __asm__("d_09cdc8c4");
extern const char nameE0847a684[] __asm__("s_0951dfdc");
extern char creatorE0847a684[] __asm__("FUN_0847a64c");
void staticInitE0847a684(int initialize, int priority) __asm__("FUN_0847a684");

void staticInitE0847a684(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0847a684A, nameE0847a684);
    if (int c = g)
        eventCreatorInit(&traceE0847a684B, nameE0847a684, creatorE0847a684);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0847a684B);
    if (int c = g)
        eventInfoFini(&traceE0847a684A);
}

extern const CHBTraceInfo traceE0848beacA __asm__("d_09cdcfe0");
extern const CHBTraceInfo traceE0848beacB __asm__("d_09cdcfd4");
extern const char nameE0848beac[] __asm__("s_0952397c");
extern char creatorE0848beac[] __asm__("FUN_0848bd08");
void staticInitE0848beac(int initialize, int priority) __asm__("FUN_0848beac");

void staticInitE0848beac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0848beacA, nameE0848beac);
    if (int c = g)
        eventCreatorInit(&traceE0848beacB, nameE0848beac, creatorE0848beac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0848beacB);
    if (int c = g)
        eventInfoFini(&traceE0848beacA);
}

extern const CHBTraceInfo traceE0848c270A __asm__("d_09cdcff0");
extern const CHBTraceInfo traceE0848c270B __asm__("d_09cdcfe4");
extern const char nameE0848c270[] __asm__("s_095239e8");
extern char creatorE0848c270[] __asm__("FUN_0848c238");
void staticInitE0848c270(int initialize, int priority) __asm__("FUN_0848c270");

void staticInitE0848c270(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0848c270A, nameE0848c270);
    if (int c = g)
        eventCreatorInit(&traceE0848c270B, nameE0848c270, creatorE0848c270);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0848c270B);
    if (int c = g)
        eventInfoFini(&traceE0848c270A);
}

extern const CHBTraceInfo traceE0848d650A __asm__("d_09cdd02c");
extern const CHBTraceInfo traceE0848d650B __asm__("d_09cdd020");
extern const char nameE0848d650[] __asm__("s_09523b94");
extern char creatorE0848d650[] __asm__("FUN_0848d5d8");
void staticInitE0848d650(int initialize, int priority) __asm__("FUN_0848d650");

void staticInitE0848d650(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0848d650A, nameE0848d650);
    if (int c = g)
        eventCreatorInit(&traceE0848d650B, nameE0848d650, creatorE0848d650);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0848d650B);
    if (int c = g)
        eventInfoFini(&traceE0848d650A);
}

extern const CHBTraceInfo traceE0848da18A __asm__("d_09cdd03c");
extern const CHBTraceInfo traceE0848da18B __asm__("d_09cdd030");
extern const char nameE0848da18[] __asm__("s_09523bdc");
extern char creatorE0848da18[] __asm__("FUN_0848d9e0");
void staticInitE0848da18(int initialize, int priority) __asm__("FUN_0848da18");

void staticInitE0848da18(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE0848da18A, nameE0848da18);
    if (int c = g)
        eventCreatorInit(&traceE0848da18B, nameE0848da18, creatorE0848da18);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE0848da18B);
    if (int c = g)
        eventInfoFini(&traceE0848da18A);
}

extern const CHBTraceInfo traceE084ca6ecA __asm__("d_09cde9b8");
extern const CHBTraceInfo traceE084ca6ecB __asm__("d_09cde9ac");
extern const char nameE084ca6ec[] __asm__("s_0953c498");
extern char creatorE084ca6ec[] __asm__("FUN_084ca6b4");
void staticInitE084ca6ec(int initialize, int priority) __asm__("FUN_084ca6ec");

void staticInitE084ca6ec(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084ca6ecA, nameE084ca6ec);
    if (int c = g)
        eventCreatorInit(&traceE084ca6ecB, nameE084ca6ec, creatorE084ca6ec);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084ca6ecB);
    if (int c = g)
        eventInfoFini(&traceE084ca6ecA);
}

extern const CHBTraceInfo traceE084cac08A __asm__("d_09cde9c8");
extern const CHBTraceInfo traceE084cac08B __asm__("d_09cde9bc");
extern const char nameE084cac08[] __asm__("s_0953c50c");
extern char creatorE084cac08[] __asm__("FUN_084cabd0");
void staticInitE084cac08(int initialize, int priority) __asm__("FUN_084cac08");

void staticInitE084cac08(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084cac08A, nameE084cac08);
    if (int c = g)
        eventCreatorInit(&traceE084cac08B, nameE084cac08, creatorE084cac08);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084cac08B);
    if (int c = g)
        eventInfoFini(&traceE084cac08A);
}

extern const CHBTraceInfo traceE084cbd48A __asm__("d_09cde9e0");
extern const CHBTraceInfo traceE084cbd48B __asm__("d_09cde9d4");
extern const char nameE084cbd48[] __asm__("s_0953c60c");
extern char creatorE084cbd48[] __asm__("FUN_084cbc40");
void staticInitE084cbd48(int initialize, int priority) __asm__("FUN_084cbd48");

void staticInitE084cbd48(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084cbd48A, nameE084cbd48);
    if (int c = g)
        eventCreatorInit(&traceE084cbd48B, nameE084cbd48, creatorE084cbd48);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084cbd48B);
    if (int c = g)
        eventInfoFini(&traceE084cbd48A);
}

extern const CHBTraceInfo traceE084cc148A __asm__("d_09cde9f0");
extern const CHBTraceInfo traceE084cc148B __asm__("d_09cde9e4");
extern const char nameE084cc148[] __asm__("s_0953c660");
extern char creatorE084cc148[] __asm__("FUN_084cc110");
void staticInitE084cc148(int initialize, int priority) __asm__("FUN_084cc148");

void staticInitE084cc148(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084cc148A, nameE084cc148);
    if (int c = g)
        eventCreatorInit(&traceE084cc148B, nameE084cc148, creatorE084cc148);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084cc148B);
    if (int c = g)
        eventInfoFini(&traceE084cc148A);
}

extern const CHBTraceInfo traceE084cceacA __asm__("d_09cdea08");
extern const CHBTraceInfo traceE084cceacB __asm__("d_09cde9fc");
extern const char nameE084cceac[] __asm__("s_0953c718");
extern char creatorE084cceac[] __asm__("FUN_084cce34");
void staticInitE084cceac(int initialize, int priority) __asm__("FUN_084cceac");

void staticInitE084cceac(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084cceacA, nameE084cceac);
    if (int c = g)
        eventCreatorInit(&traceE084cceacB, nameE084cceac, creatorE084cceac);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084cceacB);
    if (int c = g)
        eventInfoFini(&traceE084cceacA);
}

extern const CHBTraceInfo traceE084cd1f0A __asm__("d_09cdea18");
extern const CHBTraceInfo traceE084cd1f0B __asm__("d_09cdea0c");
extern const char nameE084cd1f0[] __asm__("s_0953c770");
extern char creatorE084cd1f0[] __asm__("FUN_084cd1b8");
void staticInitE084cd1f0(int initialize, int priority) __asm__("FUN_084cd1f0");

void staticInitE084cd1f0(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084cd1f0A, nameE084cd1f0);
    if (int c = g)
        eventCreatorInit(&traceE084cd1f0B, nameE084cd1f0, creatorE084cd1f0);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084cd1f0B);
    if (int c = g)
        eventInfoFini(&traceE084cd1f0A);
}

extern const CHBTraceInfo traceE084d0784A __asm__("d_09cdea58");
extern const CHBTraceInfo traceE084d0784B __asm__("d_09cdea4c");
extern const char nameE084d0784[] __asm__("s_0953ca1c");
extern char creatorE084d0784[] __asm__("FUN_084d074c");
void staticInitE084d0784(int initialize, int priority) __asm__("FUN_084d0784");

void staticInitE084d0784(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084d0784A, nameE084d0784);
    if (int c = g)
        eventCreatorInit(&traceE084d0784B, nameE084d0784, creatorE084d0784);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084d0784B);
    if (int c = g)
        eventInfoFini(&traceE084d0784A);
}

extern const CHBTraceInfo traceE084d0c28A __asm__("d_09cdea68");
extern const CHBTraceInfo traceE084d0c28B __asm__("d_09cdea5c");
extern const char nameE084d0c28[] __asm__("s_0953ca80");
extern char creatorE084d0c28[] __asm__("FUN_084d0bf0");
void staticInitE084d0c28(int initialize, int priority) __asm__("FUN_084d0c28");

void staticInitE084d0c28(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084d0c28A, nameE084d0c28);
    if (int c = g)
        eventCreatorInit(&traceE084d0c28B, nameE084d0c28, creatorE084d0c28);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084d0c28B);
    if (int c = g)
        eventInfoFini(&traceE084d0c28A);
}

extern const CHBTraceInfo traceE084d2e40A __asm__("d_09cdea80");
extern const CHBTraceInfo traceE084d2e40B __asm__("d_09cdea74");
extern const char nameE084d2e40[] __asm__("s_0953cbc8");
extern char creatorE084d2e40[] __asm__("FUN_084d2e08");
void staticInitE084d2e40(int initialize, int priority) __asm__("FUN_084d2e40");

void staticInitE084d2e40(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084d2e40A, nameE084d2e40);
    if (int c = g)
        eventCreatorInit(&traceE084d2e40B, nameE084d2e40, creatorE084d2e40);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084d2e40B);
    if (int c = g)
        eventInfoFini(&traceE084d2e40A);
}

extern const CHBTraceInfo traceE084d3294A __asm__("d_09cdea90");
extern const CHBTraceInfo traceE084d3294B __asm__("d_09cdea84");
extern const char nameE084d3294[] __asm__("s_0953cc3c");
extern char creatorE084d3294[] __asm__("FUN_084d325c");
void staticInitE084d3294(int initialize, int priority) __asm__("FUN_084d3294");

void staticInitE084d3294(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084d3294A, nameE084d3294);
    if (int c = g)
        eventCreatorInit(&traceE084d3294B, nameE084d3294, creatorE084d3294);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084d3294B);
    if (int c = g)
        eventInfoFini(&traceE084d3294A);
}

extern const CHBTraceInfo traceE084da85cA __asm__("d_09cdead0");
extern const CHBTraceInfo traceE084da85cB __asm__("d_09cdeac4");
extern const char nameE084da85c[] __asm__("s_0953d2dc");
extern char creatorE084da85c[] __asm__("FUN_084da824");
void staticInitE084da85c(int initialize, int priority) __asm__("FUN_084da85c");

void staticInitE084da85c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084da85cA, nameE084da85c);
    if (int c = g)
        eventCreatorInit(&traceE084da85cB, nameE084da85c, creatorE084da85c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084da85cB);
    if (int c = g)
        eventInfoFini(&traceE084da85cA);
}

extern const CHBTraceInfo traceE084daf50A __asm__("d_09cdeae0");
extern const CHBTraceInfo traceE084daf50B __asm__("d_09cdead4");
extern const char nameE084daf50[] __asm__("s_0953d354");
extern char creatorE084daf50[] __asm__("FUN_084daf18");
void staticInitE084daf50(int initialize, int priority) __asm__("FUN_084daf50");

void staticInitE084daf50(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084daf50A, nameE084daf50);
    if (int c = g)
        eventCreatorInit(&traceE084daf50B, nameE084daf50, creatorE084daf50);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084daf50B);
    if (int c = g)
        eventInfoFini(&traceE084daf50A);
}

extern const CHBTraceInfo traceE084dbbc8A __asm__("d_09cdeaf8");
extern const CHBTraceInfo traceE084dbbc8B __asm__("d_09cdeaec");
extern const char nameE084dbbc8[] __asm__("s_0953d42c");
extern char creatorE084dbbc8[] __asm__("FUN_084dbb50");
void staticInitE084dbbc8(int initialize, int priority) __asm__("FUN_084dbbc8");

void staticInitE084dbbc8(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084dbbc8A, nameE084dbbc8);
    if (int c = g)
        eventCreatorInit(&traceE084dbbc8B, nameE084dbbc8, creatorE084dbbc8);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084dbbc8B);
    if (int c = g)
        eventInfoFini(&traceE084dbbc8A);
}

extern const CHBTraceInfo traceE084dbf0cA __asm__("d_09cdeb08");
extern const CHBTraceInfo traceE084dbf0cB __asm__("d_09cdeafc");
extern const char nameE084dbf0c[] __asm__("s_0953d4a8");
extern char creatorE084dbf0c[] __asm__("FUN_084dbed4");
void staticInitE084dbf0c(int initialize, int priority) __asm__("FUN_084dbf0c");

void staticInitE084dbf0c(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        eventInfoInit(&traceE084dbf0cA, nameE084dbf0c);
    if (int c = g)
        eventCreatorInit(&traceE084dbf0cB, nameE084dbf0c, creatorE084dbf0c);
    g = priority == k && initialize == 0;
    if (int c = g)
        eventCreatorFini(&traceE084dbf0cB);
    if (int c = g)
        eventInfoFini(&traceE084dbf0cA);
}

