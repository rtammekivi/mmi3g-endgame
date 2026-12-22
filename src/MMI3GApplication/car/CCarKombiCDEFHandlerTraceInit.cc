/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo traceConstructor __asm__("d_09cfe590");
extern const char nameConstructor[] __asm__("s_09672fd4");
extern const CHBTraceInfo traceSendInspectionReset __asm__("d_09cfe584");
extern const char nameSendInspectionReset[] __asm__("s_09673020");
extern const CHBTraceInfo traceSendSetClockDate __asm__("d_09cfe578");
extern const char nameSendSetClockDate[] __asm__("s_09673074");
extern const CHBTraceInfo traceSendSetClockTime __asm__("d_09cfe56c");
extern const char nameSendSetClockTime[] __asm__("s_096730c4");
extern const CHBTraceInfo traceSendSetClockSource __asm__("d_09cfe560");
extern const char nameSendSetClockSource[] __asm__("s_09673114");
extern const CHBTraceInfo traceSendSetBCDisplayData __asm__("d_09cfe554");
extern const char nameSendSetBCDisplayData[] __asm__("s_09673168");
extern const CHBTraceInfo traceSendResetBCDisplayData __asm__("d_09cfe548");
extern const char nameSendResetBCDisplayData[] __asm__("s_096731bc");
extern const CHBTraceInfo traceSendSetWarningVelocityData __asm__("d_09cfe53c");
extern const char nameSendSetWarningVelocityData[] __asm__("s_09673214");
extern const CHBTraceInfo traceSendSetShiftUpIndication __asm__("d_09cfe530");
extern const char nameSendSetShiftUpIndication[] __asm__("s_09673270");
extern const CHBTraceInfo traceSendSetLanguage __asm__("d_09cfe524");
extern const char nameSendSetLanguage[] __asm__("s_096732c8");
extern const CHBTraceInfo traceSendSetPressureUnit __asm__("d_09cfe518");
extern const char nameSendSetPressureUnit[] __asm__("s_09673318");
extern const CHBTraceInfo traceSendSetVolumeUnit __asm__("d_09cfe50c");
extern const char nameSendSetVolumeUnit[] __asm__("s_0967336c");
extern const CHBTraceInfo traceSendSetTemperatureUnit __asm__("d_09cfe500");
extern const char nameSendSetTemperatureUnit[] __asm__("s_096733c0");
extern const CHBTraceInfo traceSendSetDistanceUnit __asm__("d_09cfe4f4");
extern const char nameSendSetDistanceUnit[] __asm__("s_09673418");
extern const CHBTraceInfo traceSendSetDistanceSpeedUnit __asm__("d_09cfe4e8");
extern const char nameSendSetDistanceSpeedUnit[] __asm__("s_0967346c");
extern const CHBTraceInfo traceSendSetConsumptionUnit __asm__("d_09cfe4dc");
extern const char nameSendSetConsumptionUnit[] __asm__("s_096734c4");
extern const CHBTraceInfo traceSendSetClockFormat __asm__("d_09cfe4d0");
extern const char nameSendSetClockFormat[] __asm__("s_0967351c");
extern const CHBTraceInfo traceSendSetDateFormat __asm__("d_09cfe4c4");
extern const char nameSendSetDateFormat[] __asm__("s_09673570");
extern const CHBTraceInfo traceProcessStatus __asm__("d_09cfe4b8");
extern const char nameProcessStatus[] __asm__("s_096735c4");
extern const CHBTraceInfo traceProcessStatusBordComputerAnzeige __asm__("d_09cfe4ac");
extern const char nameProcessStatusBordComputerAnzeige[] __asm__("s_09673614");
extern const CHBTraceInfo traceProcessStatusBordComputerReset __asm__("d_09cfe4a0");
extern const char nameProcessStatusBordComputerReset[] __asm__("s_09673674");
extern const CHBTraceInfo traceProcessStatusGeschwindigkeitsWarnung __asm__("d_09cfe494");
extern const char nameProcessStatusGeschwindigkeitsWarnung[] __asm__("s_096736d4");
extern const CHBTraceInfo traceProcessStatusBordComputerEinheiten __asm__("d_09cfe488");
extern const char nameProcessStatusBordComputerEinheiten[] __asm__("s_09673738");
extern const CHBTraceInfo traceProcessStatusDatum __asm__("d_09cfe47c");
extern const char nameProcessStatusDatum[] __asm__("s_0967379c");
extern const CHBTraceInfo traceProcessStatusZeit __asm__("d_09cfe470");
extern const char nameProcessStatusZeit[] __asm__("s_096737f0");
extern const CHBTraceInfo traceProcessStatusUhrConfig __asm__("d_09cfe464");
extern const char nameProcessStatusUhrConfig[] __asm__("s_09673844");
extern const CHBTraceInfo traceProcessStatusSIADaten __asm__("d_09cfe458");
extern const char nameProcessStatusSIADaten[] __asm__("s_0967389c");
extern const CHBTraceInfo traceProcessStatusOelstand __asm__("d_09cfe44c");
extern const char nameProcessStatusOelstand[] __asm__("s_096738f4");

void staticInitCarKombiCDEFHandlerTraces(int initialize, int priority) __asm__("FUN_0886059c");

void staticInitCarKombiCDEFHandlerTraces(int initialize, int priority)
{
    int k = 0xffff;
    int first = priority == k;
    int starting = initialize == 1;
    int g = first & starting;
    if (int c = g)
        traceInfoInit(&traceConstructor, nameConstructor);
    if (int c = g)
        traceInfoInit(&traceSendInspectionReset, nameSendInspectionReset);
    if (int c = g)
        traceInfoInit(&traceSendSetClockDate, nameSendSetClockDate);
    if (int c = g)
        traceInfoInit(&traceSendSetClockTime, nameSendSetClockTime);
    if (int c = g)
        traceInfoInit(&traceSendSetClockSource, nameSendSetClockSource);
    if (int c = g)
        traceInfoInit(&traceSendSetBCDisplayData, nameSendSetBCDisplayData);
    if (int c = g)
        traceInfoInit(&traceSendResetBCDisplayData, nameSendResetBCDisplayData);
    if (int c = g)
        traceInfoInit(&traceSendSetWarningVelocityData, nameSendSetWarningVelocityData);
    if (int c = g)
        traceInfoInit(&traceSendSetShiftUpIndication, nameSendSetShiftUpIndication);
    if (int c = g)
        traceInfoInit(&traceSendSetLanguage, nameSendSetLanguage);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceSendSetPressureUnit, nameSendSetPressureUnit);
    if (int c = g)
        traceInfoInit(&traceSendSetVolumeUnit, nameSendSetVolumeUnit);
    if (int c = g)
        traceInfoInit(&traceSendSetTemperatureUnit, nameSendSetTemperatureUnit);
    if (int c = g)
        traceInfoInit(&traceSendSetDistanceUnit, nameSendSetDistanceUnit);
    if (int c = g)
        traceInfoInit(&traceSendSetDistanceSpeedUnit, nameSendSetDistanceSpeedUnit);
    if (int c = g)
        traceInfoInit(&traceSendSetConsumptionUnit, nameSendSetConsumptionUnit);
    if (int c = g)
        traceInfoInit(&traceSendSetClockFormat, nameSendSetClockFormat);
    if (int c = g)
        traceInfoInit(&traceSendSetDateFormat, nameSendSetDateFormat);
    if (int c = g)
        traceInfoInit(&traceProcessStatus, nameProcessStatus);
    if (int c = g)
        traceInfoInit(&traceProcessStatusBordComputerAnzeige, nameProcessStatusBordComputerAnzeige);
    first = priority == k;
    starting = initialize == 1;
    g = first & starting;
    if (int c = g)
        traceInfoInit(&traceProcessStatusBordComputerReset, nameProcessStatusBordComputerReset);
    if (int c = g)
        traceInfoInit(&traceProcessStatusGeschwindigkeitsWarnung, nameProcessStatusGeschwindigkeitsWarnung);
    if (int c = g)
        traceInfoInit(&traceProcessStatusBordComputerEinheiten, nameProcessStatusBordComputerEinheiten);
    if (int c = g)
        traceInfoInit(&traceProcessStatusDatum, nameProcessStatusDatum);
    if (int c = g)
        traceInfoInit(&traceProcessStatusZeit, nameProcessStatusZeit);
    if (int c = g)
        traceInfoInit(&traceProcessStatusUhrConfig, nameProcessStatusUhrConfig);
    if (int c = g)
        traceInfoInit(&traceProcessStatusSIADaten, nameProcessStatusSIADaten);
    if (int c = g)
        traceInfoInit(&traceProcessStatusOelstand, nameProcessStatusOelstand);
    int stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceProcessStatusOelstand);
    if (int c = g)
        traceInfoFini(&traceProcessStatusSIADaten);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceProcessStatusUhrConfig);
    if (int c = g)
        traceInfoFini(&traceProcessStatusZeit);
    if (int c = g)
        traceInfoFini(&traceProcessStatusDatum);
    if (int c = g)
        traceInfoFini(&traceProcessStatusBordComputerEinheiten);
    if (int c = g)
        traceInfoFini(&traceProcessStatusGeschwindigkeitsWarnung);
    if (int c = g)
        traceInfoFini(&traceProcessStatusBordComputerReset);
    if (int c = g)
        traceInfoFini(&traceProcessStatusBordComputerAnzeige);
    if (int c = g)
        traceInfoFini(&traceProcessStatus);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetDateFormat);
    if (int c = g)
        traceInfoFini(&traceSendSetClockFormat);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetConsumptionUnit);
    if (int c = g)
        traceInfoFini(&traceSendSetDistanceSpeedUnit);
    if (int c = g)
        traceInfoFini(&traceSendSetDistanceUnit);
    if (int c = g)
        traceInfoFini(&traceSendSetTemperatureUnit);
    if (int c = g)
        traceInfoFini(&traceSendSetVolumeUnit);
    if (int c = g)
        traceInfoFini(&traceSendSetPressureUnit);
    if (int c = g)
        traceInfoFini(&traceSendSetLanguage);
    if (int c = g)
        traceInfoFini(&traceSendSetShiftUpIndication);
    stopping = initialize == 0;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetWarningVelocityData);
    if (int c = g)
        traceInfoFini(&traceSendResetBCDisplayData);
    first = priority == k;
    g = first & stopping;
    if (int c = g)
        traceInfoFini(&traceSendSetBCDisplayData);
    if (int c = g)
        traceInfoFini(&traceSendSetClockSource);
    if (int c = g)
        traceInfoFini(&traceSendSetClockTime);
    if (int c = g)
        traceInfoFini(&traceSendSetClockDate);
    if (int c = g)
        traceInfoFini(&traceSendInspectionReset);
    if (int c = g)
        traceInfoFini(&traceConstructor);
}
