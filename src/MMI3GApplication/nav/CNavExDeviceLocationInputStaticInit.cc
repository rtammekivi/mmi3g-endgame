/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

const char *implVersion() __asm__("FUN_08e26f18");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09d10aa8");
extern const CHBTraceInfo traceRequestLISelectionCriteria __asm__("d_09d10a9c");
extern const char textRequestLISelectionCriteria[] __asm__("s_09864950");
extern const CHBTraceInfo traceRequestLILocationDescriptionTransform __asm__("d_09d10a90");
extern const char textRequestLILocationDescriptionTransform[] __asm__("s_098649a0");
extern const CHBTraceInfo traceRequestLIValueCountGet __asm__("d_09d10a84");
extern const char textRequestLIValueCountGet[] __asm__("s_098649fc");
extern const CHBTraceInfo traceRequestLIValueListGet __asm__("d_09d10a78");
extern const char textRequestLIValueListGet[] __asm__("s_09864a48");
extern const CHBTraceInfo traceRequestLIValueSpellGet __asm__("d_09d10a6c");
extern const char textRequestLIValueSpellGet[] __asm__("s_09864a94");
extern const CHBTraceInfo traceRequestLIValueDetailGet __asm__("d_09d10a60");
extern const char textRequestLIValueDetailGet[] __asm__("s_09864ae0");
extern const CHBTraceInfo traceRequestLITryBestMatch __asm__("d_09d10a54");
extern const char textRequestLITryBestMatch[] __asm__("s_09864b2c");
extern const CHBTraceInfo traceRequestLITryBestMatchPlus __asm__("d_09d10a48");
extern const char textRequestLITryBestMatchPlus[] __asm__("s_09864b78");
extern const CHBTraceInfo traceRequestSDSPrepareList __asm__("d_09d10a3c");
extern const char textRequestSDSPrepareList[] __asm__("s_09864bc8");
extern const CHBTraceInfo traceRequestSDSGetListInfo __asm__("d_09d10a30");
extern const char textRequestSDSGetListInfo[] __asm__("s_09864c14");
extern const CHBTraceInfo traceRequestSDSTranslateList __asm__("d_09d10a24");
extern const char textRequestSDSTranslateList[] __asm__("s_09864c60");
extern const CHBTraceInfo traceResponseLISelectionCriteriaDescription __asm__("d_09d10a18");
extern const char textResponseLISelectionCriteriaDescription[] __asm__("s_09864cac");
extern const CHBTraceInfo traceResponseLISelectionCriteria __asm__("d_09d10a0c");
extern const char textResponseLISelectionCriteria[] __asm__("s_09864d08");
extern const CHBTraceInfo traceResponseLILocationDescriptionTransform __asm__("d_09d10a00");
extern const char textResponseLILocationDescriptionTransform[] __asm__("s_09864d58");
extern const CHBTraceInfo traceResponseLIValueCountGet __asm__("d_09d109f4");
extern const char textResponseLIValueCountGet[] __asm__("s_09864db4");
extern const CHBTraceInfo traceResponseLIValueListGet __asm__("d_09d109e8");
extern const char textResponseLIValueListGet[] __asm__("s_09864e00");
extern const CHBTraceInfo traceResponseLIValueSpellGet __asm__("d_09d109dc");
extern const char textResponseLIValueSpellGet[] __asm__("s_09864e4c");
extern const CHBTraceInfo traceResponseLIValueDetailGet __asm__("d_09d109d0");
extern const char textResponseLIValueDetailGet[] __asm__("s_09864e98");
extern const CHBTraceInfo traceResponseLITryBestMatch __asm__("d_09d109c4");
extern const char textResponseLITryBestMatch[] __asm__("s_09864ee4");
extern const CHBTraceInfo traceResponseLITryBestMatchPlus __asm__("d_09d109b8");
extern const char textResponseLITryBestMatchPlus[] __asm__("s_09864f30");
extern const CHBTraceInfo traceGetLIValueListGetStatus __asm__("d_09d109ac");
extern const char textGetLIValueListGetStatus[] __asm__("s_09864f80");
extern const CHBTraceInfo traceResponseSDSGetListInfo __asm__("d_09d109a0");
extern const char textResponseSDSGetListInfo[] __asm__("s_09864fcc");
extern const CHBTraceInfo traceResponseSDSTranslateList __asm__("d_09d10994");
extern const char textResponseSDSTranslateList[] __asm__("s_09865018");

void staticInitNavExDeviceLocationInput(int initialize, int priority) __asm__("FUN_08e26ad4");

void staticInitNavExDeviceLocationInput(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLISelectionCriteria, textRequestLISelectionCriteria);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLILocationDescriptionTransform, textRequestLILocationDescriptionTransform);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueCountGet, textRequestLIValueCountGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueListGet, textRequestLIValueListGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueSpellGet, textRequestLIValueSpellGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLIValueDetailGet, textRequestLIValueDetailGet);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLITryBestMatch, textRequestLITryBestMatch);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestLITryBestMatchPlus, textRequestLITryBestMatchPlus);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSDSPrepareList, textRequestSDSPrepareList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSDSGetListInfo, textRequestSDSGetListInfo);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceRequestSDSTranslateList, textRequestSDSTranslateList);
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceResponseLISelectionCriteriaDescription, textResponseLISelectionCriteriaDescription);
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
        traceInfoFini(&traceResponseLISelectionCriteriaDescription);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSDSTranslateList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSDSGetListInfo);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestSDSPrepareList);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLITryBestMatchPlus);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLITryBestMatch);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueDetailGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueSpellGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueListGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLIValueCountGet);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLILocationDescriptionTransform);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceRequestLISelectionCriteria);
}
