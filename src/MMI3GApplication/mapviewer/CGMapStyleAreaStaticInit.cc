/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

class CGMapAreaStyles;

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void constructAreaStyles(CGMapAreaStyles *styles) __asm__("FUN_0927d3bc");
int hashName(const char *name, int length) __asm__("FUN_08d1dd98");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceSomethingChanged __asm__("d_09d858e4");
extern const char textSomethingChanged[] __asm__("s_099fd5e4");
extern const CHBTraceInfo traceIsVisibleForScale __asm__("d_09d858d8");
extern const char textIsVisibleForScale[] __asm__("s_099fd620");
extern const CHBTraceInfo traceGetAreaStyle __asm__("d_09d858cc");
extern const char textGetAreaStyle[] __asm__("s_099fd65c");
extern const CHBTraceInfo traceDrawText __asm__("d_09d858c0");
extern const char textDrawText[] __asm__("s_099fd694");
extern CGMapAreaStyles mapAreaStyles __asm__("d_09d85898");
extern const char textWater[] __asm__("s_099fd6c8");
extern int areaStyleHashes[17] __asm__("d_09a5f1c4");
extern const char textForest[] __asm__("s_099fd6d0");
extern const char textPark[] __asm__("s_099fd6d8");
extern const char textSettlement[] __asm__("s_099fd6e0");
extern const char textIndustry[] __asm__("s_099fd6ec");
extern const char textBuilding[] __asm__("s_099fd6f8");
extern const char textAirport[] __asm__("s_099fd704");
extern const char textRunway[] __asm__("s_099fd70c");
extern const char textPedestrian[] __asm__("s_099fd714");
extern const char textTrafficarea[] __asm__("s_099fd720");
extern const char textIsland[] __asm__("s_099fd72c");
extern const char textHospital[] __asm__("s_099fd734");
extern const char textGraveyard[] __asm__("s_099fd740");
extern const char textLandNR[] __asm__("s_099fd74c");
extern const char textLandMR[] __asm__("s_099fd754");
extern const char textLandFC[] __asm__("s_099fd75c");
extern const char textUnknown[] __asm__("s_099fd764");

void staticInitGMapStyleArea(int initialize, int priority) __asm__("FUN_0927dce4");

void staticInitGMapStyleArea(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceSomethingChanged, textSomethingChanged);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceIsVisibleForScale, textIsVisibleForScale);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetAreaStyle, textGetAreaStyle);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDrawText, textDrawText);
    if (int now = priority == 0xffff && initialize == 1)
        constructAreaStyles(&mapAreaStyles);
    if (int now = priority == 0xffff && initialize == 1) {
        areaStyleHashes[0] = hashName(textWater, -1);
        areaStyleHashes[1] = hashName(textForest, -1);
        areaStyleHashes[2] = hashName(textPark, -1);
        areaStyleHashes[3] = hashName(textSettlement, -1);
        areaStyleHashes[4] = hashName(textIndustry, -1);
        areaStyleHashes[5] = hashName(textBuilding, -1);
        areaStyleHashes[6] = hashName(textAirport, -1);
        areaStyleHashes[7] = hashName(textRunway, -1);
        areaStyleHashes[8] = hashName(textPedestrian, -1);
        areaStyleHashes[9] = hashName(textTrafficarea, -1);
        areaStyleHashes[10] = hashName(textIsland, -1);
        areaStyleHashes[11] = hashName(textHospital, -1);
        areaStyleHashes[12] = hashName(textGraveyard, -1);
        areaStyleHashes[13] = hashName(textLandNR, -1);
        areaStyleHashes[14] = hashName(textLandMR, -1);
        areaStyleHashes[15] = hashName(textLandFC, -1);
        areaStyleHashes[16] = hashName(textUnknown, -1);
    }
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDrawText);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetAreaStyle);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceIsVisibleForScale);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceSomethingChanged);
}
