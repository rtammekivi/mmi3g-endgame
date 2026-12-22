/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CNavLanguage;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructLanguage(CNavLanguage *language, int first, int second, int country) __asm__("FUN_0833a672");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceLANG __asm__("d_09d0f578");
extern const char textLANG[] __asm__("s_0984147c");
extern CNavLanguage navLanguage __asm__("d_09d0f528");
extern CNavLanguage navLanguage2 __asm__("d_09d0f52c");
extern CNavLanguage navLanguage3 __asm__("d_09d0f530");
extern CNavLanguage navLanguage4 __asm__("d_09d0f534");
extern CNavLanguage navLanguage5 __asm__("d_09d0f538");
extern CNavLanguage navLanguage6 __asm__("d_09d0f53c");
extern CNavLanguage navLanguage7 __asm__("d_09d0f540");
extern CNavLanguage navLanguage8 __asm__("d_09d0f544");
extern CNavLanguage navLanguage9 __asm__("d_09d0f548");
extern CNavLanguage navLanguage10 __asm__("d_09d0f54c");
extern CNavLanguage navLanguage11 __asm__("d_09d0f550");
extern CNavLanguage navLanguage12 __asm__("d_09d0f554");
extern CNavLanguage navLanguage13 __asm__("d_09d0f558");
extern CNavLanguage navLanguage14 __asm__("d_09d0f55c");
extern CNavLanguage navLanguage15 __asm__("d_09d0f560");
extern CNavLanguage navLanguage16 __asm__("d_09d0f564");
extern CNavLanguage navLanguage17 __asm__("d_09d0f568");
extern CNavLanguage navLanguage18 __asm__("d_09d0f56c");
extern CNavLanguage navLanguage19 __asm__("d_09d0f570");
extern CNavLanguage navLanguage20 __asm__("d_09d0f574");

void staticInitNavLanguageTable(int initialize, int priority) __asm__("FUN_08d79d9c");

void staticInitNavLanguageTable(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceLANG, textLANG);
    if (int now = priority == 0xffff && initialize == 1) {
        constructLanguage(&navLanguage, 95, 95, 0);
        constructLanguage(&navLanguage2, 100, 97, 0);
        constructLanguage(&navLanguage3, 100, 101, 0);
        constructLanguage(&navLanguage4, 101, 110, 7250);
        constructLanguage(&navLanguage5, 101, 110, 22113);
        constructLanguage(&navLanguage6, 101, 115, 5744);
        constructLanguage(&navLanguage7, 101, 115, 22113);
        constructLanguage(&navLanguage8, 102, 114, 0);
        constructLanguage(&navLanguage9, 105, 116, 0);
        constructLanguage(&navLanguage10, 110, 108, 14724);
        constructLanguage(&navLanguage11, 112, 116, 0);
        constructLanguage(&navLanguage12, 115, 118, 0);
        constructLanguage(&navLanguage13, 116, 114, 0);
        constructLanguage(&navLanguage14, 110, 108, 2220);
        constructLanguage(&navLanguage15, 101, 110, 7250);
        constructLanguage(&navLanguage16, 101, 110, 7250);
        constructLanguage(&navLanguage17, 101, 110, 7250);
        constructLanguage(&navLanguage18, 101, 110, 7250);
        constructLanguage(&navLanguage19, 101, 110, 7250);
        constructLanguage(&navLanguage20, 88, 88, 65535);
    }
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceLANG);
}
