/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int gA089c0054(char *) __asm__("FUN_089c1e7c");
int gB089c0054(char *) __asm__("FUN_089c1ed8");
int gC089c0054(char *) __asm__("FUN_089c1f28");
int gD089c0054(char *) __asm__("FUN_089c1fa4");
int gE089c0054(int) __asm__("FUN_080491bc");

extern const CHBTraceInfo i089c0054 __asm__("d_09d08be0");
extern const char s00[] __asm__("s_0971bdd0");
extern const char s01[] __asm__("s_0971bde8");
extern const char s02[] __asm__("s_0971be00");
extern const char s03[] __asm__("s_0971be18");
extern const char s04[] __asm__("s_0971be30");
extern const char s05[] __asm__("s_0971be48");
extern const char s06[] __asm__("s_0971be60");
extern const char s07[] __asm__("s_0971be78");
extern const char s08[] __asm__("s_0971be90");
extern const char s09[] __asm__("s_0971bea8");
extern const char s10[] __asm__("s_0971bec0");
extern const char s11[] __asm__("s_0971bed8");
extern const char s12[] __asm__("s_0971bef0");
extern const char s13[] __asm__("s_0971bf08");
extern const char s14[] __asm__("s_0971bf20");
extern const char s15[] __asm__("s_0971bf38");
extern const char s16[] __asm__("s_0971bf50");
extern const char s17[] __asm__("s_0971bf68");
extern const char s18[] __asm__("s_0971bf80");
extern const char s19[] __asm__("s_0971bf84");
extern const char s20[] __asm__("s_0971bf88");

void f089c0054(char *self, char *p) __asm__("FUN_089c0054");
void f089c0054(char *self, char *p)
{
    CHBTrace t(&i089c0054);
    if (t.isEnabled(64))
        t.debug(s00, gA089c0054(p + 4));
    if (t.isEnabled(64))
        t.debug(s01, gB089c0054(p + 8));
    if (t.isEnabled(64))
        t.debug(s02, gC089c0054(p + 12));
    t.info(s03, *(unsigned char *)(p + 16));
    t.info(s04, *(unsigned char *)(p + 17));
    t.info(s05, *(int *)(p + 20));
    if (t.isEnabled(64))
        t.debug(s06, *(int *)(p + 28) + 17);
    if (t.isEnabled(64))
        t.debug(s07, *(int *)(p + 32) + 17);
    if (t.isEnabled(64))
        t.debug(s08, *(int *)(p + 36) + 17);
    if (t.isEnabled(64))
        t.debug(s09, *(int *)(p + 40) + 17);
    if (t.isEnabled(64))
        t.debug(s10, *(int *)(p + 44) + 17);
    if (t.isEnabled(64))
        t.debug(s11, *(int *)(p + 48) + 17);
    if (t.isEnabled(64))
        t.debug(s12, gD089c0054(p + 52));
    t.info(s13, *(int *)(p + 56));
    if (t.isEnabled(64))
        t.debug(s14, gE089c0054(*(int *)(p + 56)));
    t.info(s15, *(unsigned char *)(p + 60));
    t.info(s16, *(unsigned char *)(p + 61));
    t.info(s17, *(unsigned char *)(p + 62));
    t.info(s20, *(int *)(p + 64) ? s18 : s19);
    __asm__ volatile("" : : "r"(p));
}
