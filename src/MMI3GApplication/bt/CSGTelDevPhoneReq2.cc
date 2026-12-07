/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CTelDevFlagnwEj=0x0807e738 _ZN11CTelDevFlagC1Ev=0x084a8434 _ZN10CTelDevIntnwEj=0x0807e738 _ZN10CTelDevIntC1Ei=0x084a6f80 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGTelDevPhone.h"

extern const CHBTraceInfo traceTelDevPhone __asm__("d_09cddca4");
extern const int noRequestId __asm__("d_09931fc8");
extern const char msgSS_CallBarringAbort[] __asm__("s_0952f324");
extern const char msgSS_CallBarringAbortNoId[] __asm__("s_0952f354");

void CSGTelDevPhone::requestSS_CallBarring_Abort()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSS_CallBarringAbort);
    if (m_ids[4] != noRequestId) {
        m_ids[2] = noRequestId;
        m_api.abort(m_ids[4]);
        m_ids[4] = noRequestId;
    } else {
        trace.error(msgSS_CallBarringAbortNoId);
    }
}

struct CTelDevInt {
    CTelDevInt(int v);
    void *operator new(unsigned size) throw();
    int m_0;
    int m_4;
};

extern const char msgSetMuteState[] __asm__("s_0952f4f0");

void CSGTelDevPhone::requestSetMuteState(const int &v)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSetMuteState, v);
    CSGTelDevPhoneApi *api = &m_api;
    CTelDevInt *o = new CTelDevInt(v);
    api->CallSetMuteState(v, (int)o);
}

extern const char msgRestoreFactorySettings[] __asm__("s_0952efa0");
extern const char nameNetAccess[] __asm__("s_0952efd0");

void CSGTelDevPhone::requestRestoreFactorySettings()
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgRestoreFactorySettings);
    m_api.setName(CHBString(nameNetAccess));
    m_api.Call_RestoreFactorySettings(0);
    m_api.clearName();
}

extern const char msgSS_CallForward[] __asm__("s_0952f414");

void CSGTelDevPhone::requestSS_CallForward(const int &a, const int &b, const int &c, const int &d, const int &e,
                                           const int &f)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSS_CallForward);
    m_api.CallSS_CallForward(a, b, c, d, e, f, 0);
}

struct CTelDevFlag {
    CTelDevFlag();
    void *operator new(unsigned size) throw();
    int m_0;
    int m_4;
};

extern const char msgSS_CallBarring[] __asm__("s_0952f2fc");

void CSGTelDevPhone::requestSS_CallBarring(const int &a, const int &b, const int &c, const int &d)
{
    CHBTrace trace(&traceTelDevPhone);
    trace.info(msgSS_CallBarring);
    if (b == 8) {
        int code = 4;
        (*(CbFn1 *)(*(char **)callbacks() + 0x130))(callbacks(), &code);
    } else {
        CTelDevFlag *o = new CTelDevFlag;
        o->m_4 = 1;
        m_ids[4] = m_api.CallSS_CallBarring(a, b, c, d, (int)o);
    }
}
