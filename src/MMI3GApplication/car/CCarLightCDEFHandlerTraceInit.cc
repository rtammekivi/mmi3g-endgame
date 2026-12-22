/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceConstructor __asm__("d_09cfea78");
extern const char nameConstructor[] __asm__("s_096762ec");
extern const CHBTraceInfo traceSendSetExtLightComingHome __asm__("d_09cfea6c");
extern const char nameSendSetExtLightComingHome[] __asm__("s_09676338");
extern const CHBTraceInfo traceSendSwitchExtLightLeavingHome __asm__("d_09cfea60");
extern const char nameSendSwitchExtLightLeavingHome[] __asm__("s_09676394");
extern const CHBTraceInfo traceSendSetExtLightSwitchOnSensitivity __asm__("d_09cfea54");
extern const char nameSendSetExtLightSwitchOnSensitivity[] __asm__("s_096763f4");
extern const CHBTraceInfo traceSendSwitchExtLightFullBeam __asm__("d_09cfea48");
extern const char nameSendSwitchExtLightFullBeam[] __asm__("s_09676458");
extern const CHBTraceInfo traceSendSwitchExtLightDayLight __asm__("d_09cfea3c");
extern const char nameSendSwitchExtLightDayLight[] __asm__("s_096764b4");
extern const CHBTraceInfo traceSendSwitchExtLightTouristLight __asm__("d_09cfea30");
extern const char nameSendSwitchExtLightTouristLight[] __asm__("s_09676510");
extern const CHBTraceInfo traceSendSetIntLightActiveProfile __asm__("d_09cfea24");
extern const char nameSendSetIntLightActiveProfile[] __asm__("s_09676570");
extern const CHBTraceInfo traceSendSetIntLightStandard __asm__("d_09cfea18");
extern const char nameSendSetIntLightStandard[] __asm__("s_096765cc");
extern const CHBTraceInfo traceSendSetIntLightHighway __asm__("d_09cfea0c");
extern const char nameSendSetIntLightHighway[] __asm__("s_09676624");
extern const CHBTraceInfo traceSendSetIntLightCity __asm__("d_09cfea00");
extern const char nameSendSetIntLightCity[] __asm__("s_0967667c");
extern const CHBTraceInfo traceSendSetIntLightCockpit __asm__("d_09cfe9f4");
extern const char nameSendSetIntLightCockpit[] __asm__("s_096766d0");
extern const CHBTraceInfo traceSendSetIntLightFond __asm__("d_09cfe9e8");
extern const char nameSendSetIntLightFond[] __asm__("s_09676728");
extern const CHBTraceInfo traceSendSetIntLightAddon1 __asm__("d_09cfe9dc");
extern const char nameSendSetIntLightAddon1[] __asm__("s_0967677c");
extern const CHBTraceInfo traceSendSetIntLightAddon2 __asm__("d_09cfe9d0");
extern const char nameSendSetIntLightAddon2[] __asm__("s_096767d4");
extern const CHBTraceInfo traceProcessStatus __asm__("d_09cfe9c4");
extern const char nameProcessStatus[] __asm__("s_0967682c");
extern const CHBTraceInfo traceProcessStatusInnenLichtConfig __asm__("d_09cfe9b8");
extern const char nameProcessStatusInnenLichtConfig[] __asm__("s_0967687c");
extern const CHBTraceInfo traceProcessStatusInnenLichtProfil __asm__("d_09cfe9ac");
extern const char nameProcessStatusInnenLichtProfil[] __asm__("s_096768dc");
extern const CHBTraceInfo traceProcessStatusInnenLichtDaten __asm__("d_09cfe9a0");
extern const char nameProcessStatusInnenLichtDaten[] __asm__("s_0967693c");
extern const CHBTraceInfo traceProcessStatusComingLeavingTime __asm__("d_09cfe994");
extern const char nameProcessStatusComingLeavingTime[] __asm__("s_09676998");
extern const CHBTraceInfo traceProcessStatusFahrlicht __asm__("d_09cfe988");
extern const char nameProcessStatusFahrlicht[] __asm__("s_096769f8");
extern const CHBTraceInfo traceSendIntLightValues __asm__("d_09cfe97c");
extern const char nameSendIntLightValues[] __asm__("s_09676a50");

void staticInitCarLightCDEFHandlerTraces(int initialize, int priority) __asm__("FUN_0886853c");

void staticInitCarLightCDEFHandlerTraces(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceConstructor, nameConstructor);
    if (int c = g)
        traceInfoInit(&traceSendSetExtLightComingHome, nameSendSetExtLightComingHome);
    if (int c = g)
        traceInfoInit(&traceSendSwitchExtLightLeavingHome, nameSendSwitchExtLightLeavingHome);
    if (int c = g)
        traceInfoInit(&traceSendSetExtLightSwitchOnSensitivity, nameSendSetExtLightSwitchOnSensitivity);
    if (int c = g)
        traceInfoInit(&traceSendSwitchExtLightFullBeam, nameSendSwitchExtLightFullBeam);
    if (int c = g)
        traceInfoInit(&traceSendSwitchExtLightDayLight, nameSendSwitchExtLightDayLight);
    if (int c = g)
        traceInfoInit(&traceSendSwitchExtLightTouristLight, nameSendSwitchExtLightTouristLight);
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightActiveProfile, nameSendSetIntLightActiveProfile);
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightStandard, nameSendSetIntLightStandard);
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightHighway, nameSendSetIntLightHighway);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightCity, nameSendSetIntLightCity);
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightCockpit, nameSendSetIntLightCockpit);
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightFond, nameSendSetIntLightFond);
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightAddon1, nameSendSetIntLightAddon1);
    if (int c = g)
        traceInfoInit(&traceSendSetIntLightAddon2, nameSendSetIntLightAddon2);
    if (int c = g)
        traceInfoInit(&traceProcessStatus, nameProcessStatus);
    if (int c = g)
        traceInfoInit(&traceProcessStatusInnenLichtConfig, nameProcessStatusInnenLichtConfig);
    if (int c = g)
        traceInfoInit(&traceProcessStatusInnenLichtProfil, nameProcessStatusInnenLichtProfil);
    if (int c = g)
        traceInfoInit(&traceProcessStatusInnenLichtDaten, nameProcessStatusInnenLichtDaten);
    if (int c = g)
        traceInfoInit(&traceProcessStatusComingLeavingTime, nameProcessStatusComingLeavingTime);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceProcessStatusFahrlicht, nameProcessStatusFahrlicht);
    if (int c = g)
        traceInfoInit(&traceSendIntLightValues, nameSendIntLightValues);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendIntLightValues);
    if (int c = g)
        traceInfoFini(&traceProcessStatusFahrlicht);
    if (int c = g)
        traceInfoFini(&traceProcessStatusComingLeavingTime);
    if (int c = g)
        traceInfoFini(&traceProcessStatusInnenLichtDaten);
    if (int c = g)
        traceInfoFini(&traceProcessStatusInnenLichtProfil);
    if (int c = g)
        traceInfoFini(&traceProcessStatusInnenLichtConfig);
    if (int c = g)
        traceInfoFini(&traceProcessStatus);
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightAddon2);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightAddon1);
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightFond);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightCockpit);
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightCity);
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightHighway);
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightStandard);
    if (int c = g)
        traceInfoFini(&traceSendSetIntLightActiveProfile);
    if (int c = g)
        traceInfoFini(&traceSendSwitchExtLightTouristLight);
    if (int c = g)
        traceInfoFini(&traceSendSwitchExtLightDayLight);
    if (int c = g)
        traceInfoFini(&traceSendSwitchExtLightFullBeam);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetExtLightSwitchOnSensitivity);
    if (int c = g)
        traceInfoFini(&traceSendSwitchExtLightLeavingHome);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetExtLightComingHome);
    if (int c = g)
        traceInfoFini(&traceConstructor);
}
