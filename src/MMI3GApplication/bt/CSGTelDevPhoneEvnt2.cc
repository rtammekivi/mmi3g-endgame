/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CTelNameVersionC1Ev=0x08f7c064 _ZN15CTelNameVersionD1Ev=0x08f7c0d0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"
#include "CTelNameVersion.h"

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const char msgPhoneEvFacilityLock[] __asm__("s_095300d0");
extern const char errPhoneEvFacilityLock[] __asm__("s_095300fc");

void CSGTelDevPhone::Evnt_PhoneEvFacilityLock(const int &a, const int &b, const int &c, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvFacilityLock);
    if (gcf == 0) {
        if (b != 8)
            (*(CbFn4 *)(*(char **)callbacks() + 0x134))(callbacks(), &a, &b, &c);
        else
            (*(CbFn1 *)(*(char **)callbacks() + 0x164))(callbacks(), &a);
    } else
        trace.error(errPhoneEvFacilityLock);
}

typedef void (*CbFn6)(void *, const int *, const int *, const int *, const int *, const int *, const int *);

extern const char msgPhoneEvCallforward[] __asm__("s_09530130");
extern const char errPhoneEvCallforward[] __asm__("s_0953015c");

void CSGTelDevPhone::Evnt_PhoneEvCallforward(const int &a, const int &b, const int &c, const int &d, const int &e,
                                             const int &f, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvCallforward);
    if (gcf == 0)
        (*(CbFn6 *)(*(char **)callbacks() + 0x13c))(callbacks(), &a, &b, &c, &d, &e, &f);
    else
        trace.error(errPhoneEvCallforward);
}

extern const char msgPhoneEvNameVersion[] __asm__("s_0952ffac");

void CSGTelDevPhone::Evnt_PhoneEvNameVersion(const CHBString &name, const CHBString &version, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvNameVersion, name.c_str(), version.c_str(), gcf);
    CTelNameVersion nv;
    if (gcf == 0) {
        nv.m_name = name;
        nv.m_version = version;
        (*(CbFn1 *)(*(char **)callbacks() + 32))(callbacks(), (const int *)&nv);
    }
}
