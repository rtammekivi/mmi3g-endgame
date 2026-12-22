/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN14CHBServiceBaseC2Ev=0x08075388 _ZN14CHBServiceBaseD2Ev=0x080753b4 _ZN17CSPSwdlClientStubC2Ev=0x086bf72c _ZN17CSPSwdlClientStubD2Ev=0x086bf758 _ZN14CSwdlGpsClientC1Ej=0x086aadcc _ZN12CSwdlGpsPortC2Ev=0x08fa1bd0 _ZN12CSwdlGpsPortD2Ev=0x08fa1cec _ZN8CSwdlGpsC1Ev=0x086ab484 _ZN8CSwdlGpsD0Ev=0x086ab314 _ZN8CSwdlGpsD1Ev=0x086ab3e4 _ZTV8CSwdlGps=0x095c259c */
#include "CSwdlGps.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"
#include "CSwdlGpsClient.h"

extern const CHBTraceInfo s_traceTimer __asm__("d_09ce4c54");
extern const char s_name[] __asm__("s_095c26fc");
extern const char s_device[] __asm__("s_095c2620");
extern const char s_illegalVersion[] __asm__("s_095c264c");
extern const char s_retry[] __asm__("s_095c2634");
extern const char s_giveUp[] __asm__("s_095c263c");
extern const char s_version[] __asm__("s_095c266c");
extern const char s_notBuiltIn[] __asm__("s_095c2684");
extern const char s_notOpened[] __asm__("s_095c26d8");

CSwdlGps::CSwdlGps() : m_client(0), m_timer(this, CHBString(s_name))
{
    m_timer.start(2000, 45);
}

CSwdlGps::~CSwdlGps()
{
    if (m_client) {
        delete m_client;
        m_client = 0;
    }
}

void CSwdlGps::onTimer(const CSWTimer *timer)
{
    CHBTrace trace(&s_traceTimer);
    if (m_timer.matches(timer)) {
        if (isOpen())
            close();
        open(0, CHBString(s_device), 1);
        CSwdlGpsVersion version;
        if (readVersion(version) && !m_client) {
            close();
            unsigned number = version.m_version;
            bool illegal = number == 0xffffffff || number == 0;
            if (illegal) {
                trace.error(s_illegalVersion, number, m_timer.remaining() ? s_retry : s_giveUp);
            } else {
                trace.info(s_version, number);
                m_client = new CSwdlGpsClient(number);
                m_timer.stop();
            }
        } else if (!m_timer.remaining()) {
            trace.info(s_notBuiltIn);
            CASWDownloadCtrlDataContainer *container = swdlContainer();
            container->setGpsPresent(false);
            container->updateGpsState();
        } else {
            trace.info(s_notOpened);
        }
        reset();
    }
}
