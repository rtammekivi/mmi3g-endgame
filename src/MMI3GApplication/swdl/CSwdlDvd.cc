/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN14CHBServiceBaseC2Ev=0x08075388 _ZN14CHBServiceBaseD2Ev=0x080753b4 _ZN17CSPSwdlClientStubC2Ev=0x086bf72c _ZN17CSPSwdlClientStubD2Ev=0x086bf758 _ZN14CSwdlDvdClientC1Ev=0x086b0258 _ZN25CSGDriveControlClientBaseC2EPv=0x08449074 _ZN25CSGDriveControlClientBaseD2Ev=0x084490e0 _ZN8CSwdlDvdC1Ev=0x086b1158 _ZN8CSwdlDvdD0Ev=0x086b0fc8 _ZN8CSwdlDvdD1Ev=0x086b10b0 _ZTV8CSwdlDvd=0x095c473c */
#include "CSwdlDvd.h"
#include "CHBTrace.h"
#include "CSwdlDvdClient.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int initDrive(CSGDriveControlClientBase *client) __asm__("FUN_083cc2b0");
void readDriveInfo(CSGDriveControlClientBase *client) __asm__("FUN_083cc424");

extern const CHBTraceInfo s_traceTimer __asm__("d_09ce4e98");
extern const CHBTraceInfo s_traceDriveInfo __asm__("d_09ce4e80");
extern const char s_fourCharacters[] __asm__("s_095c4828");
extern const char s_versions[] __asm__("s_095c4834");
extern const char s_noClient[] __asm__("s_095c4860");
extern char s_driveContext[] __asm__("s_095c487c");
extern const char s_timerName[] __asm__("s_095c4894");

static inline const char *timerName(const char *s)
{
    if (s)
        return s;
    return 0;
}

CSwdlDvd::CSwdlDvd()
    : CSGDriveControlClientBase(s_driveContext),
      m_driveInfoReceived(0),
      m_initialized(0),
      m_client(0),
      m_timer(this, CHBString(timerName(s_timerName)))
{
    m_client = new CSwdlDvdClient;
    request(0x80000005, true);
    m_timer.start(3000, 20);
}

CSwdlDvd::~CSwdlDvd()
{
    if (m_client) {
        delete m_client;
        m_client = 0;
    }
}

void CSwdlDvd::onTimer(const CSWTimer *timer)
{
    CHBTrace trace(&s_traceTimer);
    if (m_timer.matches(timer)) {
        if (!m_initialized) {
            initDrive(this);
        } else if (m_driveInfoReceived == 1) {
            m_timer.stop();
            request(0x80000001, false);
        } else {
            readDriveInfo(this);
        }
    }
}

void CSwdlDvd::parseVersion(const CHBString &text, unsigned &hwIndex, unsigned &swVersion)
{
    char digits[4] = { 0 };
    hwIndex = 0;
    swVersion = 0;
    scanText(text.c_str(), s_fourCharacters, &digits[0], &digits[1], &digits[2], &digits[3]);
    hwIndex = digits[1] - '0';
    hwIndex += (digits[0] - '0') * 10;
    for (int i = 0; i <= 3; i++) {
        if (digits[i] >= '0' && digits[i] <= '9') {
            swVersion |= digits[i] - '0';
            if (i == 3)
                swVersion <<= 8;
            else
                swVersion <<= 4;
        } else if (digits[i] >= 'a' && digits[i] <= 'z') {
            swVersion = swVersion << 8 | (digits[i] - 32);
        } else if (digits[i] >= 'A' && digits[i] <= 'Z') {
            swVersion = swVersion << 8 | digits[i];
        }
    }
}

void CSwdlDvd::responseDriveInfo(const CSwdlDriveInfo &info)
{
    CHBTrace trace(&s_traceDriveInfo);
    m_driveInfoReceived = 1;
    unsigned swVersion = 0;
    unsigned hwIndex = 0;
    parseVersion(info.m_version, hwIndex, swVersion);
    trace.info(s_versions, hwIndex, swVersion);
    if (m_client)
        m_client->setVersion(swVersion, hwIndex);
    else
        trace.error(s_noClient);
}
