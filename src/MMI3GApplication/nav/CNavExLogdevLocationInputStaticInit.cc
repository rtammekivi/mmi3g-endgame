/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_08e300b4");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09d10f60");
extern const CHBTraceInfo traceRequestLISelectionCriteriaStart __asm__("d_09d10f54");
extern const char textRequestLISelectionCriteriaStart[] __asm__("s_09868350");
extern const CHBTraceInfo traceRequestLILocationDescriptionTransformStart __asm__("d_09d10f48");
extern const char textRequestLILocationDescriptionTransformStart[] __asm__("s_098683a4");
extern const CHBTraceInfo traceRequestLIValueCountGetStart __asm__("d_09d10f3c");
extern const char textRequestLIValueCountGetStart[] __asm__("s_09868404");
extern const CHBTraceInfo traceRequestLIValueListGetStart __asm__("d_09d10f30");
extern const char textRequestLIValueListGetStart[] __asm__("s_09868454");
extern const CHBTraceInfo traceRequestLIValueSpellGetStart __asm__("d_09d10f24");
extern const char textRequestLIValueSpellGetStart[] __asm__("s_098684a4");
extern const CHBTraceInfo traceRequestLIValueDetailGetStart __asm__("d_09d10f18");
extern const char textRequestLIValueDetailGetStart[] __asm__("s_098684f4");
extern const CHBTraceInfo traceRequestLITryBestMatchStart __asm__("d_09d10f0c");
extern const char textRequestLITryBestMatchStart[] __asm__("s_09868544");
extern const CHBTraceInfo traceRequestLITryBestMatchPlusStart __asm__("d_09d10f00");
extern const char textRequestLITryBestMatchPlusStart[] __asm__("s_09868594");
extern const CHBTraceInfo traceRequestSDSPrepareList __asm__("d_09d10ef4");
extern const char textRequestSDSPrepareList[] __asm__("s_098685e8");
extern const CHBTraceInfo traceRequestSDSGetListInfo __asm__("d_09d10ee8");
extern const char textRequestSDSGetListInfo[] __asm__("s_09868634");
extern const CHBTraceInfo traceRequestSDSTranslateList __asm__("d_09d10edc");
extern const char textRequestSDSTranslateList[] __asm__("s_09868680");
extern const CHBTraceInfo traceResponseLISelectionCriteria __asm__("d_09d10ed0");
extern const char textResponseLISelectionCriteria[] __asm__("s_098686cc");
extern const CHBTraceInfo traceResponseLILocationDescriptionTransform __asm__("d_09d10ec4");
extern const char textResponseLILocationDescriptionTransform[] __asm__("s_0986871c");
extern const CHBTraceInfo traceResponseLIValueCountGet __asm__("d_09d10eb8");
extern const char textResponseLIValueCountGet[] __asm__("s_09868778");
extern const CHBTraceInfo traceResponseLIValueListGet __asm__("d_09d10eac");
extern const char textResponseLIValueListGet[] __asm__("s_098687c4");
extern const CHBTraceInfo traceResponseLIValueSpellGet __asm__("d_09d10ea0");
extern const char textResponseLIValueSpellGet[] __asm__("s_09868810");
extern const CHBTraceInfo traceResponseLIValueDetailGet __asm__("d_09d10e94");
extern const char textResponseLIValueDetailGet[] __asm__("s_0986885c");
extern const CHBTraceInfo traceResponseLITryBestMatch __asm__("d_09d10e88");
extern const char textResponseLITryBestMatch[] __asm__("s_098688a8");
extern const CHBTraceInfo traceResponseLITryBestMatchPlus __asm__("d_09d10e7c");
extern const char textResponseLITryBestMatchPlus[] __asm__("s_098688f4");
extern const CHBTraceInfo traceGetLIValueListGetStatus __asm__("d_09d10e70");
extern const char textGetLIValueListGetStatus[] __asm__("s_09868944");
extern const CHBTraceInfo traceResponseSDSGetListInfo __asm__("d_09d10e64");
extern const char textResponseSDSGetListInfo[] __asm__("s_09868990");
extern const CHBTraceInfo traceResponseSDSTranslateList __asm__("d_09d10e58");
extern const char textResponseSDSTranslateList[] __asm__("s_098689dc");

void staticInitNavExLogdevLocationInput(int initialize, int priority) __asm__("FUN_08e2fc94");

void staticInitNavExLogdevLocationInput(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLISelectionCriteriaStart, textRequestLISelectionCriteriaStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLILocationDescriptionTransformStart, textRequestLILocationDescriptionTransformStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueCountGetStart, textRequestLIValueCountGetStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueListGetStart, textRequestLIValueListGetStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueSpellGetStart, textRequestLIValueSpellGetStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueDetailGetStart, textRequestLIValueDetailGetStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLITryBestMatchStart, textRequestLITryBestMatchStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLITryBestMatchPlusStart, textRequestLITryBestMatchPlusStart);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSDSPrepareList, textRequestSDSPrepareList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSDSGetListInfo, textRequestSDSGetListInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSDSTranslateList, textRequestSDSTranslateList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLISelectionCriteria, textResponseLISelectionCriteria);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLILocationDescriptionTransform, textResponseLILocationDescriptionTransform);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLIValueCountGet, textResponseLIValueCountGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLIValueListGet, textResponseLIValueListGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLIValueSpellGet, textResponseLIValueSpellGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLIValueDetailGet, textResponseLIValueDetailGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLITryBestMatch, textResponseLITryBestMatch);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLITryBestMatchPlus, textResponseLITryBestMatchPlus);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceGetLIValueListGetStatus, textGetLIValueListGetStatus);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseSDSGetListInfo, textResponseSDSGetListInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseSDSTranslateList, textResponseSDSTranslateList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseSDSTranslateList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseSDSGetListInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceGetLIValueListGetStatus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLITryBestMatchPlus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLITryBestMatch);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLIValueDetailGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLIValueSpellGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLIValueListGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLIValueCountGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLILocationDescriptionTransform);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceResponseLISelectionCriteria);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSDSTranslateList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSDSGetListInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSDSPrepareList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLITryBestMatchPlusStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLITryBestMatchStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueDetailGetStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueSpellGetStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueListGetStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueCountGetStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLILocationDescriptionTransformStart);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLISelectionCriteriaStart);
}
