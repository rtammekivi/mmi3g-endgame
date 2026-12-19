/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceExtLightAvailable __asm__("d_09cfeb8c");
extern const CHBTraceInfo traceIntLightCapabilities __asm__("d_09cfeb80");
extern const CHBTraceInfo traceLightValue __asm__("d_09cfebd4");
extern const char sLightValue[] __asm__("s_09677d64");
extern int lightValue __asm__("d_09a3bb4c");
extern const char s_096777c4[];
extern const char s_09677800[];
extern const char s_09677830[];
extern const char s_09677864[];
extern const char s_09677770[];
extern const char s_09677778[];
extern const char s_09677784[];
extern const char s_0967778c[];
extern const char s_09677794[];
extern const char s_0967779c[];
extern const char s_096777a4[];
extern const char s_096777ac[];
extern const char *const unknownProfile __asm__("s_09a3bb38");

const char *availabilityName(int v) __asm__("FUN_0886abdc");

class ExtLightAvailable {
public:
    ExtLightAvailable(const ExtLightAvailable &other);
    ~ExtLightAvailable();

    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
};

class IntLightCapabilities {
public:
    IntLightCapabilities(const IntLightCapabilities &other);
    ~IntLightCapabilities();

    int cabinLightStandard;
    int cabinLightHighway;
    int cabinLightCity;
    int cabinLightCockpit;
    int cabinLightFond;
    int cabinLightAddOn1;
    int cabinLightAddOn2;
    int cabinLightOFF;
};

const char *lightProfileName(int profile) __asm__("FUN_0886ac64");
void notifyExtLightAvailable(ExtLightAvailable caps) __asm__("FUN_0886ad00");
void notifyIntLightCapabilities(IntLightCapabilities caps) __asm__("FUN_0886adb8");
void storeLightValue(void *self, const int &v) __asm__("FUN_0886b7f0");

const char *lightProfileName(int profile)
{
    switch (profile) {
    case 0:
        return s_09677770;
    case 1:
        return s_09677778;
    case 2:
        return s_09677784;
    case 3:
        return s_0967778c;
    case 4:
        return s_09677794;
    case 5:
        return s_0967779c;
    case 6:
        return s_096777a4;
    case 7:
        return s_096777ac;
    default:
        return unknownProfile;
    }
}

void notifyExtLightAvailable(ExtLightAvailable caps)
{
    CHBTrace trace(&traceExtLightAvailable);
    if (trace.isEnabled(64))
        trace.debug(s_096777c4, availabilityName(caps.a0), availabilityName(caps.a1), availabilityName(caps.a2));
    if (trace.isEnabled(64))
        trace.debug(s_09677800, availabilityName(caps.a3), availabilityName(caps.a4), availabilityName(caps.a5));
}

void notifyIntLightCapabilities(IntLightCapabilities caps)
{
    CHBTrace trace(&traceIntLightCapabilities);
    if (trace.isEnabled(64))
        trace.debug(s_09677830, availabilityName(caps.cabinLightStandard), availabilityName(caps.cabinLightHighway),
                    availabilityName(caps.cabinLightCity), availabilityName(caps.cabinLightCockpit));
    if (trace.isEnabled(64))
        trace.debug(s_09677864, availabilityName(caps.cabinLightFond), availabilityName(caps.cabinLightAddOn1),
                    availabilityName(caps.cabinLightAddOn2), availabilityName(caps.cabinLightOFF));
}

void storeLightValue(void *self, const int &v)
{
    CHBTrace trace(&traceLightValue);
    trace.info(sLightValue, v);
    lightValue = v;
    lightValue = v;
}
