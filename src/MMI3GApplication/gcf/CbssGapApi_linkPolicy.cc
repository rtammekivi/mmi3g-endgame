/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memset=0x0804b7cc */
#include "CHBTrace.h"

extern "C" void *memset(void *dst, int value, unsigned size);

struct CGapParameter {
    void set(const char *name)
    {
        memset(this, 0, sizeof *this);
        m_name = name;
        m_type = 1;
    }

    const char *m_name;
    int m_type;
    const char *m_text;
    int m_value;
};

class CtemicscpCallback;

class CbssGapApi {
public:
    int linkPolicySet(CtemicscpCallback *cookie, int inbound, int outbound) __asm__("FUN_0922a1c0");

private:
    int request(CtemicscpCallback *cookie, const char *name, CGapParameter *parameters, int count)
        __asm__("FUN_09229adc");
};

extern const CHBTraceInfo traceGapApi __asm__("d_09d83528");
extern const char sBssGapLinkPolicySet[] __asm__("s_099e7694");
extern const char sInboundMasterSlaveSwitch[] __asm__("s_099e8350");
extern const char sInboundHoldMode[] __asm__("s_099e836c");
extern const char sInboundSniffMode[] __asm__("s_099e8380");
extern const char sInboundParkMode[] __asm__("s_099e8394");
extern const char sOutboundMasterSlaveSwitch[] __asm__("s_099e83a8");
extern const char sOutboundHoldMode[] __asm__("s_099e83c8");
extern const char sOutboundSniffMode[] __asm__("s_099e83dc");
extern const char sOutboundParkMode[] __asm__("s_099e83f0");
extern const char sBssGapMasterSlaveSwitchAllowed[] __asm__("s_099e8404");
extern const char sBssGapMasterSlaveSwitchNotAllowed[] __asm__("s_099e8428");
extern const char sBssGapHoldModeOn[] __asm__("s_099e8450");
extern const char sBssGapHoldModeOff[] __asm__("s_099e8468");
extern const char sBssGapSniffModeOn[] __asm__("s_099e8480");
extern const char sBssGapSniffModeOff[] __asm__("s_099e8498");
extern const char sBssGapParkModeOn[] __asm__("s_099e84b0");
extern const char sBssGapParkModeOff[] __asm__("s_099e84c8");

static inline const char *switchMode(int enabled)
{
    return enabled ? sBssGapMasterSlaveSwitchAllowed : sBssGapMasterSlaveSwitchNotAllowed;
}

static inline const char *holdMode(int enabled)
{
    return enabled ? sBssGapHoldModeOn : sBssGapHoldModeOff;
}

static inline const char *sniffMode(int enabled)
{
    return enabled ? sBssGapSniffModeOn : sBssGapSniffModeOff;
}

static inline const char *parkMode(int enabled)
{
    return enabled ? sBssGapParkModeOn : sBssGapParkModeOff;
}

int CbssGapApi::linkPolicySet(CtemicscpCallback *cookie, int inbound, int outbound)
{
    CGapParameter parameters[8];
    parameters[0].set(sInboundMasterSlaveSwitch);
    parameters[1].set(sInboundHoldMode);
    parameters[2].set(sInboundSniffMode);
    parameters[3].set(sInboundParkMode);
    parameters[4].set(sOutboundMasterSlaveSwitch);
    parameters[5].set(sOutboundHoldMode);
    parameters[6].set(sOutboundSniffMode);
    parameters[7].set(sOutboundParkMode);
    parameters[0].m_text = switchMode(inbound & 1);
    parameters[1].m_text = holdMode(inbound & 2);
    parameters[2].m_text = sniffMode(inbound & 4);
    parameters[3].m_text = parkMode(inbound & 8);
    parameters[4].m_text = switchMode(outbound & 1);
    parameters[5].m_text = holdMode(outbound & 2);
    parameters[6].m_text = sniffMode(outbound & 4);
    parameters[7].m_text = parkMode(outbound & 8);
    CHBTrace trace(&traceGapApi);
    return request(cookie, sBssGapLinkPolicySet, parameters, 8);
}
