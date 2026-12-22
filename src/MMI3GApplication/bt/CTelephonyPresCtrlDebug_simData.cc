/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo simDataTrace __asm__("d_09d06134");
extern const CHBString nullString __asm__("d_09a6b4c0");
extern const char msgSimIdNull[] __asm__("s_096f432c");
extern const char msgSimId[] __asm__("s_096f4354");
extern const char msgImsiNull[] __asm__("s_096f4368");
extern const char msgImsi[] __asm__("s_096f4390");
extern const char msgNadImeiNull[] __asm__("s_096f43a4");
extern const char msgNadImei[] __asm__("s_096f43d0");
extern const char msgMeImeiNull[] __asm__("s_096f43e8");
extern const char msgMeImei[] __asm__("s_096f4414");
extern const char msgMeBdAddrNull[] __asm__("s_096f4428");
extern const char msgMeBdAddr[] __asm__("s_096f4454");

enum { TRACE_DEBUG = 64 };

struct SPhoneIdentifiers {
    CHBString m_imsi;
    CHBString m_simId;
    CHBString m_nadImei;
    CHBString m_meImei;
    CHBString m_meBdAddr;
};

class CTelephonyDeviceData {
public:
    const SPhoneIdentifiers &identifiers() const { return m_identifiers; }

private:
    char m_0[180];
    SPhoneIdentifiers m_identifiers;
};

extern CTelephonyDeviceData *telephonyDeviceData __asm__("d_09a50458");

int traceIdentifiers() __asm__("FUN_0897c40c");
int traceIdentifiers()
{
    CHBTrace trace(&simDataTrace);
    if (telephonyDeviceData->identifiers().m_simId == nullString)
        trace.info(msgSimIdNull);
    else if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgSimId, telephonyDeviceData->identifiers().m_simId.c_str());
    if (telephonyDeviceData->identifiers().m_imsi == nullString)
        trace.info(msgImsiNull);
    else if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgImsi, telephonyDeviceData->identifiers().m_imsi.c_str());
    if (telephonyDeviceData->identifiers().m_nadImei == nullString)
        trace.info(msgNadImeiNull);
    else if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgNadImei, telephonyDeviceData->identifiers().m_nadImei.c_str());
    if (telephonyDeviceData->identifiers().m_meImei == nullString)
        trace.info(msgMeImeiNull);
    else if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgMeImei, telephonyDeviceData->identifiers().m_meImei.c_str());
    if (telephonyDeviceData->identifiers().m_meBdAddr == nullString)
        trace.info(msgMeBdAddrNull);
    else if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgMeBdAddr, telephonyDeviceData->identifiers().m_meBdAddr.c_str());
    return 1;
}
