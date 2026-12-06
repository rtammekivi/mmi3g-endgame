/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const char msgPhoneEvHandsfree[] __asm__("s_0953057c");
extern const char errPhoneEvHandsfree[] __asm__("s_095305bc");
extern const char msgPhoneEvDump[] __asm__("s_0953051c");
extern const CHBTraceInfo traceTelDevPhoneHandsfree __asm__("d_09cddc98");
extern const char msgNetAccessEvNadStatus[] __asm__("s_0952feb4");
extern const char msgPhoneEvTempstate[] __asm__("s_0952fefc");
extern const char msgPhoneEvCallRelease[] __asm__("s_09530000");
extern const char msgPhoneEvMobilestandard[] __asm__("s_09530484");
extern const char msgPhoneEvMuteState[] __asm__("s_095304d4");
extern const char msgPhoneEvRegisterstate[] __asm__("s_09530528");
extern const char msgPhoneEvImei[] __asm__("s_09530190");
extern const char errPhoneEvImei[] __asm__("s_095301b4");
extern const char msgPhoneEvClip[] __asm__("s_095301e0");
extern const char errPhoneEvClip[] __asm__("s_095300a4");
extern const char msgPhoneEvColp[] __asm__("s_09530204");
extern const char errPhoneEvColp[] __asm__("s_095300a4");
extern const char msgPhoneEvColr[] __asm__("s_09530228");
extern const char errPhoneEvColr[] __asm__("s_095300a4");
extern const char msgPhoneEvCallwaiting[] __asm__("s_09530020");
extern const char errPhoneEvCallwaiting[] __asm__("s_0953004c");
extern const char msgPhoneEvClir[] __asm__("s_09530080");
extern const char errPhoneEvClir[] __asm__("s_095300a4");

void CSGTelDevPhone::Evnt_NetAccessEvNadStatus(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgNetAccessEvNadStatus, value, gcf);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 16))(callbacks(), &value);
}

void CSGTelDevPhone::Evnt_PhoneEvTempstate(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvTempstate, value, gcf);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 36))(callbacks(), &value);
}

void CSGTelDevPhone::Evnt_PhoneEvCallRelease(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvCallRelease, value, gcf);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 44))(callbacks(), &value);
}

void CSGTelDevPhone::Evnt_PhoneEvMobilestandard(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvMobilestandard, value, gcf);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 60))(callbacks(), &value);
}

void CSGTelDevPhone::Evnt_PhoneEvMuteState(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvMuteState, value, gcf);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 64))(callbacks(), &value);
}

void CSGTelDevPhone::Evnt_PhoneEvRegisterstate(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvRegisterstate, value, gcf);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 68))(callbacks(), &value);
}

void CSGTelDevPhone::Evnt_PhoneEvImei(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvImei);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 0x144))(callbacks(), &value);
    else
        trace.error(errPhoneEvImei);
}

void CSGTelDevPhone::Evnt_PhoneEvClip(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvClip);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 0x14c))(callbacks(), &value);
    else
        trace.error(errPhoneEvClip);
}

void CSGTelDevPhone::Evnt_PhoneEvColp(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvColp);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 0x150))(callbacks(), &value);
    else
        trace.error(errPhoneEvColp);
}

void CSGTelDevPhone::Evnt_PhoneEvColr(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvColr);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 0x154))(callbacks(), &value);
    else
        trace.error(errPhoneEvColr);
}

void CSGTelDevPhone::Evnt_PhoneEvCallwaiting(const int &a, const int &b, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvCallwaiting);
    if (gcf == 0)
        (*(CbFn *)(*(char **)callbacks() + 0x124))(callbacks(), &a, &b);
    else
        trace.error(errPhoneEvCallwaiting);
}

void CSGTelDevPhone::Evnt_PhoneEvClir(const int &a, const int &b, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvClir);
    if (gcf == 0)
        (*(CbFn *)(*(char **)callbacks() + 0x12c))(callbacks(), &a, &b);
    else
        trace.error(errPhoneEvClir);
}

void CSGTelDevPhone::Evnt_PhoneEvHandsfree(const int &value, int gcf)
{
    CHBTrace trace(&traceTelDevPhoneHandsfree);
    trace.info(msgPhoneEvHandsfree, gcf, value);
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 72))(callbacks(), &value);
    else
        trace.error(errPhoneEvHandsfree);
}

void CSGTelDevPhone::Evnt_PhoneEvDump(const CHBString &dump, int gcf)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgPhoneEvDump, dump.c_str());
    if (gcf == 0)
        (*(CbFn1 *)(*(char **)callbacks() + 0x170))(callbacks(), (const int *)&dump);
}
