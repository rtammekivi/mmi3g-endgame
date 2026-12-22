/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void lockInit(void *lock, int recursive, int shared) __asm__("FUN_080847d8");
void lockFini(void *lock) __asm__("FUN_080847ec");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const CHBTraceInfo tiCDomainPostStartupGetInstance __asm__("d_09d02388");
extern const char sCDomainPostStartupGetInstance[] __asm__("s_096ae9ac");
extern const CHBTraceInfo tiCDomainPostStartupConstruct __asm__("d_09d0237c");
extern const char sCDomainPostStartupConstruct[] __asm__("s_096ae9e4");
extern const CHBTraceInfo tiCDomainPostStartupSetNotification __asm__("d_09d02370");
extern const char sCDomainPostStartupSetNotification[] __asm__("s_096aea18");
extern const CHBTraceInfo tiCDomainPostStartupActivate __asm__("d_09d02364");
extern const char sCDomainPostStartupActivate[] __asm__("s_096aea54");
extern const CHBTraceInfo tiCDomainPostStartupDeleteThis __asm__("d_09d02358");
extern const char sCDomainPostStartupDeleteThis[] __asm__("s_096aea88");
extern const CHBTraceInfo tiCDomainPostStartupConstructor __asm__("d_09d0234c");
extern const char sCDomainPostStartupConstructor[] __asm__("s_096aeac0");
extern char lockCDomainPostStartup __asm__("d_09d02344");
extern const CHBTraceInfo tiCDomainSupportPackageGetInstance __asm__("d_09d023d8");
extern const char sCDomainSupportPackageGetInstance[] __asm__("s_096aee14");
extern const CHBTraceInfo tiCDomainSupportPackageActivate __asm__("d_09d023cc");
extern const char sCDomainSupportPackageActivate[] __asm__("s_096aee50");
extern const CHBTraceInfo tiCDomainSupportPackageConstruct __asm__("d_09d023c0");
extern const char sCDomainSupportPackageConstruct[] __asm__("s_096aee88");
extern const CHBTraceInfo tiCDomainSupportPackageUpdateDomainState __asm__("d_09d023b4");
extern const char sCDomainSupportPackageUpdateDomainState[] __asm__("s_096aeec0");
extern const CHBTraceInfo tiCDomainSupportPackageSetNotification __asm__("d_09d023a8");
extern const char sCDomainSupportPackageSetNotification[] __asm__("s_096aef00");
extern const CHBTraceInfo tiCDomainSupportPackageDeleteThis __asm__("d_09d0239c");
extern const char sCDomainSupportPackageDeleteThis[] __asm__("s_096aef40");
extern char lockCDomainSupportPackage __asm__("d_09d02394");
extern const CHBTraceInfo tiCDomainSwdlGetInstance __asm__("d_09d02428");
extern const char sCDomainSwdlGetInstance[] __asm__("s_096af038");
extern const CHBTraceInfo tiCDomainSwdlConstruct __asm__("d_09d0241c");
extern const char sCDomainSwdlConstruct[] __asm__("s_096af068");
extern const CHBTraceInfo tiCDomainSwdlUpdateDomainState __asm__("d_09d02410");
extern const char sCDomainSwdlUpdateDomainState[] __asm__("s_096af098");
extern const CHBTraceInfo tiCDomainSwdlProcessEvent __asm__("d_09d02404");
extern const char sCDomainSwdlProcessEvent[] __asm__("s_096af0d0");
extern const CHBTraceInfo tiCDomainSwdlSetNotification __asm__("d_09d023f8");
extern const char sCDomainSwdlSetNotification[] __asm__("s_096af100");
extern const CHBTraceInfo tiCDomainSwdlDeleteThis __asm__("d_09d023ec");
extern const char sCDomainSwdlDeleteThis[] __asm__("s_096af134");
extern char lockCDomainSwdl __asm__("d_09d023e4");
extern const CHBTraceInfo tiCDomainSDSGetInstance __asm__("d_09d02478");
extern const char sCDomainSDSGetInstance[] __asm__("s_096af2d4");
extern const CHBTraceInfo tiCDomainSDSConstruct __asm__("d_09d0246c");
extern const char sCDomainSDSConstruct[] __asm__("s_096af304");
extern const CHBTraceInfo tiCDomainSDSProcessTimerEvent __asm__("d_09d02460");
extern const char sCDomainSDSProcessTimerEvent[] __asm__("s_096af330");
extern const CHBTraceInfo tiCDomainSDSProcessTTSEvent __asm__("d_09d02454");
extern const char sCDomainSDSProcessTTSEvent[] __asm__("s_096af364");
extern const CHBTraceInfo tiCDomainSDSSetNotification __asm__("d_09d02448");
extern const char sCDomainSDSSetNotification[] __asm__("s_096af398");
extern const CHBTraceInfo tiCDomainSDSDeleteThis __asm__("d_09d0243c");
extern const char sCDomainSDSDeleteThis[] __asm__("s_096af3cc");
extern char lockCDomainSDS __asm__("d_09d02434");
extern const CHBTraceInfo tiCDomainCarGetInstance __asm__("d_09d024bc");
extern const char sCDomainCarGetInstance[] __asm__("s_096af4dc");
extern const CHBTraceInfo tiCDomainCarConstruct __asm__("d_09d024b0");
extern const char sCDomainCarConstruct[] __asm__("s_096af50c");
extern const CHBTraceInfo tiCDomainCarProcessEvent __asm__("d_09d024a4");
extern const char sCDomainCarProcessEvent[] __asm__("s_096af538");
extern const CHBTraceInfo tiCDomainCarSetNotification __asm__("d_09d02498");
extern const char sCDomainCarSetNotification[] __asm__("s_096af568");
extern const CHBTraceInfo tiCDomainCarDeleteThis __asm__("d_09d0248c");
extern const char sCDomainCarDeleteThis[] __asm__("s_096af59c");
extern char lockCDomainCar __asm__("d_09d02484");
extern const CHBTraceInfo tiCDomainInfoGetInstance __asm__("d_09d02500");
extern const char sCDomainInfoGetInstance[] __asm__("s_096af6b0");
extern const CHBTraceInfo tiCDomainInfoConstruct __asm__("d_09d024f4");
extern const char sCDomainInfoConstruct[] __asm__("s_096af6e0");
extern const CHBTraceInfo tiCDomainInfoProcessEvent __asm__("d_09d024e8");
extern const char sCDomainInfoProcessEvent[] __asm__("s_096af710");
extern const CHBTraceInfo tiCDomainInfoSetNotification __asm__("d_09d024dc");
extern const char sCDomainInfoSetNotification[] __asm__("s_096af740");
extern const CHBTraceInfo tiCDomainInfoDeleteThis __asm__("d_09d024d0");
extern const char sCDomainInfoDeleteThis[] __asm__("s_096af774");
extern char lockCDomainInfo __asm__("d_09d024c8");
extern const CHBTraceInfo tiCDomainNavGetInstance __asm__("d_09d02550");
extern const char sCDomainNavGetInstance[] __asm__("s_096af9ac");
extern const CHBTraceInfo tiCDomainNavConstruct __asm__("d_09d02544");
extern const char sCDomainNavConstruct[] __asm__("s_096af9dc");
extern const CHBTraceInfo tiCDomainNavSetNotification __asm__("d_09d02538");
extern const char sCDomainNavSetNotification[] __asm__("s_096afa08");
extern const CHBTraceInfo tiCDomainNavProcessNaviEvent __asm__("d_09d0252c");
extern const char sCDomainNavProcessNaviEvent[] __asm__("s_096afa3c");
extern const CHBTraceInfo tiCDomainNavProcessTimerEvent __asm__("d_09d02520");
extern const char sCDomainNavProcessTimerEvent[] __asm__("s_096afa70");
extern const CHBTraceInfo tiCDomainNavDeleteThis __asm__("d_09d02514");
extern const char sCDomainNavDeleteThis[] __asm__("s_096afaa4");
extern char lockCDomainNav __asm__("d_09d0250c");
extern const CHBTraceInfo tiCDomainPhoneGetInstance __asm__("d_09d02594");
extern const char sCDomainPhoneGetInstance[] __asm__("s_096afbd4");
extern const CHBTraceInfo tiCDomainPhoneConstruct __asm__("d_09d02588");
extern const char sCDomainPhoneConstruct[] __asm__("s_096afc04");
extern const CHBTraceInfo tiCDomainPhoneProcessEvent __asm__("d_09d0257c");
extern const char sCDomainPhoneProcessEvent[] __asm__("s_096afc34");
extern const CHBTraceInfo tiCDomainPhoneSetNotification __asm__("d_09d02570");
extern const char sCDomainPhoneSetNotification[] __asm__("s_096afc68");
extern const CHBTraceInfo tiCDomainPhoneDeleteThis __asm__("d_09d02564");
extern const char sCDomainPhoneDeleteThis[] __asm__("s_096afc9c");
extern char lockCDomainPhone __asm__("d_09d0255c");
extern const CHBTraceInfo tiCDomainAddressbookGetInstance __asm__("d_09d025d8");
extern const char sCDomainAddressbookGetInstance[] __asm__("s_096afdcc");
extern const CHBTraceInfo tiCDomainAddressbookConstruct __asm__("d_09d025cc");
extern const char sCDomainAddressbookConstruct[] __asm__("s_096afe04");
extern const CHBTraceInfo tiCDomainAddressbookProcessEvent __asm__("d_09d025c0");
extern const char sCDomainAddressbookProcessEvent[] __asm__("s_096afe38");
extern const CHBTraceInfo tiCDomainAddressbookSetNotification __asm__("d_09d025b4");
extern const char sCDomainAddressbookSetNotification[] __asm__("s_096afe70");
extern const CHBTraceInfo tiCDomainAddressbookDeleteThis __asm__("d_09d025a8");
extern const char sCDomainAddressbookDeleteThis[] __asm__("s_096afeac");
extern char lockCDomainAddressbook __asm__("d_09d025a0");
extern const CHBTraceInfo tiCDomainMediaGetInstance __asm__("d_09d02634");
extern const char sCDomainMediaGetInstance[] __asm__("s_096b00b4");
extern const CHBTraceInfo tiCDomainMediaConstruct __asm__("d_09d02628");
extern const char sCDomainMediaConstruct[] __asm__("s_096b00e4");
extern const CHBTraceInfo tiCDomainMediaActivate __asm__("d_09d0261c");
extern const char sCDomainMediaActivate[] __asm__("s_096b0114");
extern const CHBTraceInfo tiCDomainMediaProcessMediaEvent __asm__("d_09d02610");
extern const char sCDomainMediaProcessMediaEvent[] __asm__("s_096b0144");
extern const CHBTraceInfo tiCDomainMediaProcessTimerEvent __asm__("d_09d02604");
extern const char sCDomainMediaProcessTimerEvent[] __asm__("s_096b017c");
extern const CHBTraceInfo tiCDomainMediaSetNotification __asm__("d_09d025f8");
extern const char sCDomainMediaSetNotification[] __asm__("s_096b01b4");
extern const CHBTraceInfo tiCDomainMediaDeleteThis __asm__("d_09d025ec");
extern const char sCDomainMediaDeleteThis[] __asm__("s_096b01e8");
extern char lockCDomainMedia __asm__("d_09d025e4");
extern const CHBTraceInfo tiCDomainTunerGetInstance __asm__("d_09d02690");
extern const char sCDomainTunerGetInstance[] __asm__("s_096b042c");
extern const CHBTraceInfo tiCDomainTunerConstruct __asm__("d_09d02684");
extern const char sCDomainTunerConstruct[] __asm__("s_096b045c");
extern const CHBTraceInfo tiCDomainTunerActivate __asm__("d_09d02678");
extern const char sCDomainTunerActivate[] __asm__("s_096b048c");
extern const CHBTraceInfo tiCDomainTunerProcessAudioEvent __asm__("d_09d0266c");
extern const char sCDomainTunerProcessAudioEvent[] __asm__("s_096b04bc");
extern const CHBTraceInfo tiCDomainTunerProcessTimerEvent __asm__("d_09d02660");
extern const char sCDomainTunerProcessTimerEvent[] __asm__("s_096b04f4");
extern const CHBTraceInfo tiCDomainTunerSetNotification __asm__("d_09d02654");
extern const char sCDomainTunerSetNotification[] __asm__("s_096b052c");
extern const CHBTraceInfo tiCDomainTunerDeleteThis __asm__("d_09d02648");
extern const char sCDomainTunerDeleteThis[] __asm__("s_096b0560");
extern char lockCDomainTuner __asm__("d_09d02640");

void staticInitCDomainPostStartup(int initialize, int priority) __asm__("FUN_088e7360");
void staticInitCDomainPostStartup(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainPostStartupGetInstance, sCDomainPostStartupGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainPostStartupConstruct, sCDomainPostStartupConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainPostStartupSetNotification, sCDomainPostStartupSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainPostStartupActivate, sCDomainPostStartupActivate);
    if (int now = run)
        traceInfoInit(&tiCDomainPostStartupDeleteThis, sCDomainPostStartupDeleteThis);
    if (int now = run)
        traceInfoInit(&tiCDomainPostStartupConstructor, sCDomainPostStartupConstructor);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainPostStartup, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainPostStartup);
    if (int now = run)
        traceInfoFini(&tiCDomainPostStartupConstructor);
    if (int now = run)
        traceInfoFini(&tiCDomainPostStartupDeleteThis);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainPostStartupActivate);
    if (int now = run)
        traceInfoFini(&tiCDomainPostStartupSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainPostStartupConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainPostStartupGetInstance);
}

void staticInitCDomainSupportPackage(int initialize, int priority) __asm__("FUN_088e79f4");
void staticInitCDomainSupportPackage(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainSupportPackageGetInstance, sCDomainSupportPackageGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainSupportPackageActivate, sCDomainSupportPackageActivate);
    if (int now = run)
        traceInfoInit(&tiCDomainSupportPackageConstruct, sCDomainSupportPackageConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainSupportPackageUpdateDomainState, sCDomainSupportPackageUpdateDomainState);
    if (int now = run)
        traceInfoInit(&tiCDomainSupportPackageSetNotification, sCDomainSupportPackageSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainSupportPackageDeleteThis, sCDomainSupportPackageDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainSupportPackage, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainSupportPackage);
    if (int now = run)
        traceInfoFini(&tiCDomainSupportPackageDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainSupportPackageSetNotification);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainSupportPackageUpdateDomainState);
    if (int now = run)
        traceInfoFini(&tiCDomainSupportPackageConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainSupportPackageActivate);
    if (int now = run)
        traceInfoFini(&tiCDomainSupportPackageGetInstance);
}

void staticInitCDomainSwdl(int initialize, int priority) __asm__("FUN_088e8070");
void staticInitCDomainSwdl(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainSwdlGetInstance, sCDomainSwdlGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainSwdlConstruct, sCDomainSwdlConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainSwdlUpdateDomainState, sCDomainSwdlUpdateDomainState);
    if (int now = run)
        traceInfoInit(&tiCDomainSwdlProcessEvent, sCDomainSwdlProcessEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainSwdlSetNotification, sCDomainSwdlSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainSwdlDeleteThis, sCDomainSwdlDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainSwdl, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainSwdl);
    if (int now = run)
        traceInfoFini(&tiCDomainSwdlDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainSwdlSetNotification);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainSwdlProcessEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainSwdlUpdateDomainState);
    if (int now = run)
        traceInfoFini(&tiCDomainSwdlConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainSwdlGetInstance);
}

void staticInitCDomainSDS(int initialize, int priority) __asm__("FUN_088e8788");
void staticInitCDomainSDS(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainSDSGetInstance, sCDomainSDSGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainSDSConstruct, sCDomainSDSConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainSDSProcessTimerEvent, sCDomainSDSProcessTimerEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainSDSProcessTTSEvent, sCDomainSDSProcessTTSEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainSDSSetNotification, sCDomainSDSSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainSDSDeleteThis, sCDomainSDSDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainSDS, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainSDS);
    if (int now = run)
        traceInfoFini(&tiCDomainSDSDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainSDSSetNotification);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainSDSProcessTTSEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainSDSProcessTimerEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainSDSConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainSDSGetInstance);
}

void staticInitCDomainCar(int initialize, int priority) __asm__("FUN_088e8ce4");
void staticInitCDomainCar(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainCarGetInstance, sCDomainCarGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainCarConstruct, sCDomainCarConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainCarProcessEvent, sCDomainCarProcessEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainCarSetNotification, sCDomainCarSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainCarDeleteThis, sCDomainCarDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainCar, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainCar);
    if (int now = run)
        traceInfoFini(&tiCDomainCarDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainCarSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainCarProcessEvent);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainCarConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainCarGetInstance);
}

void staticInitCDomainInfo(int initialize, int priority) __asm__("FUN_088e924c");
void staticInitCDomainInfo(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainInfoGetInstance, sCDomainInfoGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainInfoConstruct, sCDomainInfoConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainInfoProcessEvent, sCDomainInfoProcessEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainInfoSetNotification, sCDomainInfoSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainInfoDeleteThis, sCDomainInfoDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainInfo, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainInfo);
    if (int now = run)
        traceInfoFini(&tiCDomainInfoDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainInfoSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainInfoProcessEvent);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainInfoConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainInfoGetInstance);
}

void staticInitCDomainNav(int initialize, int priority) __asm__("FUN_088e9a18");
void staticInitCDomainNav(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainNavGetInstance, sCDomainNavGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainNavConstruct, sCDomainNavConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainNavSetNotification, sCDomainNavSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainNavProcessNaviEvent, sCDomainNavProcessNaviEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainNavProcessTimerEvent, sCDomainNavProcessTimerEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainNavDeleteThis, sCDomainNavDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainNav, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainNav);
    if (int now = run)
        traceInfoFini(&tiCDomainNavDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainNavProcessTimerEvent);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainNavProcessNaviEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainNavSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainNavConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainNavGetInstance);
}

void staticInitCDomainPhone(int initialize, int priority) __asm__("FUN_088ea0e8");
void staticInitCDomainPhone(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainPhoneGetInstance, sCDomainPhoneGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainPhoneConstruct, sCDomainPhoneConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainPhoneProcessEvent, sCDomainPhoneProcessEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainPhoneSetNotification, sCDomainPhoneSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainPhoneDeleteThis, sCDomainPhoneDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainPhone, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainPhone);
    if (int now = run)
        traceInfoFini(&tiCDomainPhoneDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainPhoneSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainPhoneProcessEvent);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainPhoneConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainPhoneGetInstance);
}

void staticInitCDomainAddressbook(int initialize, int priority) __asm__("FUN_088ea650");
void staticInitCDomainAddressbook(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainAddressbookGetInstance, sCDomainAddressbookGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainAddressbookConstruct, sCDomainAddressbookConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainAddressbookProcessEvent, sCDomainAddressbookProcessEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainAddressbookSetNotification, sCDomainAddressbookSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainAddressbookDeleteThis, sCDomainAddressbookDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainAddressbook, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainAddressbook);
    if (int now = run)
        traceInfoFini(&tiCDomainAddressbookDeleteThis);
    if (int now = run)
        traceInfoFini(&tiCDomainAddressbookSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainAddressbookProcessEvent);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainAddressbookConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainAddressbookGetInstance);
}

void staticInitCDomainMedia(int initialize, int priority) __asm__("FUN_088eae48");
void staticInitCDomainMedia(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainMediaGetInstance, sCDomainMediaGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainMediaConstruct, sCDomainMediaConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainMediaActivate, sCDomainMediaActivate);
    if (int now = run)
        traceInfoInit(&tiCDomainMediaProcessMediaEvent, sCDomainMediaProcessMediaEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainMediaProcessTimerEvent, sCDomainMediaProcessTimerEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainMediaSetNotification, sCDomainMediaSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainMediaDeleteThis, sCDomainMediaDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainMedia, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainMedia);
    if (int now = run)
        traceInfoFini(&tiCDomainMediaDeleteThis);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainMediaSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainMediaProcessTimerEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainMediaProcessMediaEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainMediaActivate);
    if (int now = run)
        traceInfoFini(&tiCDomainMediaConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainMediaGetInstance);
}

void staticInitCDomainTuner(int initialize, int priority) __asm__("FUN_088eb610");
void staticInitCDomainTuner(int initialize, int priority)
{
    const int all = 0xffff;
    int run;
    run = priority == all && initialize == 1;
    if (int now = run)
        traceInfoInit(&tiCDomainTunerGetInstance, sCDomainTunerGetInstance);
    if (int now = run)
        traceInfoInit(&tiCDomainTunerConstruct, sCDomainTunerConstruct);
    if (int now = run)
        traceInfoInit(&tiCDomainTunerActivate, sCDomainTunerActivate);
    if (int now = run)
        traceInfoInit(&tiCDomainTunerProcessAudioEvent, sCDomainTunerProcessAudioEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainTunerProcessTimerEvent, sCDomainTunerProcessTimerEvent);
    if (int now = run)
        traceInfoInit(&tiCDomainTunerSetNotification, sCDomainTunerSetNotification);
    if (int now = run)
        traceInfoInit(&tiCDomainTunerDeleteThis, sCDomainTunerDeleteThis);
    run = priority == all && initialize == 1;
    if (int now = run)
        lockInit(&lockCDomainTuner, 1, 0);
    run = priority == all && initialize == 0;
    if (int now = run)
        lockFini(&lockCDomainTuner);
    if (int now = run)
        traceInfoFini(&tiCDomainTunerDeleteThis);
    run = priority == all && initialize == 0;
    if (int now = run)
        traceInfoFini(&tiCDomainTunerSetNotification);
    if (int now = run)
        traceInfoFini(&tiCDomainTunerProcessTimerEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainTunerProcessAudioEvent);
    if (int now = run)
        traceInfoFini(&tiCDomainTunerActivate);
    if (int now = run)
        traceInfoFini(&tiCDomainTunerConstruct);
    if (int now = run)
        traceInfoFini(&tiCDomainTunerGetInstance);
}
