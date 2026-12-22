/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN14CHBServiceBaseC2Ev=0x08075388 _ZN14CHBServiceBaseD2Ev=0x080753b4 _ZN17CSPSwdlClientStubC2Ev=0x086bf72c _ZN17CSPSwdlClientStubD2Ev=0x086bf758 _ZN13CSWDLITClientC1Ei=0x086ad278 _ZN31CSGTelephonyDevicePhoneListenerC2Ev=0x084d9348 _ZN31CSGTelephonyDevicePhoneListenerD2Ev=0x084d936c _ZN23CSPHTelephonyClientBaseC2EPv=0x087307e0 _ZN23CSPHTelephonyClientBaseD2Ev=0x0873084c _ZN7CSWDLITC1Ev=0x086af870 _ZN7CSWDLITD0Ev=0x086af650 _ZN7CSWDLITD1Ev=0x086af788 _ZTV7CSWDLIT=0x095c3d2c */
/* asmtree-syms: */
#include "CSWDLIT.h"
#include "CASWDownloadCtrlDataContainer.h"
#include "CHBTrace.h"
#include "CSWDLITClient.h"
#include "CSWFile.h"

class CSGTelephonyDevicePhoneNotificationEvent {
public:
    int m_0[6];
    int m_type;
    int m_id;
};

class CSGTelephonyDevicePhoneProxy {
public:
    static CSGTelephonyDevicePhoneProxy *createProxy(const char *name) __asm__("FUN_084d78c8");
    void release() __asm__("FUN_084d793c");
    void requestNotification(unsigned id, CSGTelephonyDevicePhoneListener *listener) __asm__("FUN_084d799c");
    void removeNotification(CSGTelephonyDevicePhoneListener *listener) __asm__("FUN_084d79c4");
    const int &hardwareStatus(int &result) const
    {
        result = m_hardwareStatusResult;
        return m_hardwareStatus;
    }

private:
    char m_0[100];
    int m_hardwareStatus;
    char m_104[276];
    int m_hardwareStatusResult;
};

extern const CHBTraceInfo s_traceProcessEvent __asm__("d_09ce4df8");
extern const CHBTraceInfo s_traceHardwareStatus __asm__("d_09ce4e04");
extern const CHBTraceInfo s_traceCtor __asm__("d_09ce4e10");
extern const char s_presCtrl[] __asm__("s_095c3fa4");
extern const char s_nadPhone[] __asm__("s_095c3fc8");
extern const char s_timerName[] __asm__("s_095c3fb8");
extern const char s_event[] __asm__("s_095c3f88");
extern const char s_detectedPath[] __asm__("s_095c3edc");
extern const char s_hardwareStatus[] __asm__("s_095c3f04");
extern const char s_hardwareStatusUpdate[] __asm__("s_095c3f14");
extern const char s_connected[] __asm__("s_095c3f2c");
extern const char s_notConnected[] __asm__("s_095c3f54");

static inline int isNadReady(int state)
{
    return state != 1 && state != 6;
}

CSWDLIT::CSWDLIT()
    : CSPHTelephonyClientBase((void *)s_presCtrl),
      m_client(0),
      m_timer(this, CHBString(s_timerName)),
      m_isDetected(0),
      m_isConnected(0)
{
    CHBTrace trace(&s_traceCtor);
    CSPHTelephonyClientBase::request(0xc0000000, true);
    CSPHTelephonyClientBase::request(0xc0000000, false);
    m_phone = CSGTelephonyDevicePhoneProxy::createProxy(s_nadPhone);
    m_phone->requestNotification(0xc0000000, this);
    CSWFileReader reader;
    if (reader.exists(CSWString(s_detectedPath), 0)) {
        m_isDetected = 1;
        m_client = new CSWDLITClient(0);
        m_timer.start(120000, 1);
    } else {
        m_isDetected = 0;
    }
}

CSWDLIT::~CSWDLIT()
{
    if (m_phone) {
        m_phone->removeNotification(this);
        m_phone->release();
        m_phone = 0;
    }
    if (m_client) {
        delete m_client;
        m_client = 0;
    }
}

void CSWDLIT::onTimer(const CSWTimer *timer)
{
    if (m_timer.matches(timer)) {
        CSWFileWriter writer;
        writer.remove(CSWString(s_detectedPath));
        m_isDetected = 0;
        if (m_client)
            m_client->setNadAvailable(0);
    }
}

void CSWDLIT::saveDetected(int state)
{
    if (!m_isDetected) {
        CSWFileWriter writer;
        writer.create(CSWString(s_detectedPath));
        writer.open(CSWString(s_detectedPath), 1);
        CSWString line;
        line << CSWString(s_hardwareStatus) << state;
        writer.writeLine(line);
        m_isDetected = 1;
    }
}

void CSWDLIT::onHardwareStatusUpdate(const int &state, const int &result)
{
    CHBTrace trace(&s_traceHardwareStatus);
    trace.info(s_hardwareStatusUpdate, state, result);
    if (result == 2 && state != 0 && state != 2) {
        if (isNadReady(state) && !m_isConnected) {
            trace.info(s_connected);
            m_timer.stop();
            saveDetected(state);
            if (!m_client)
                m_client = new CSWDLITClient(1);
            else
                m_client->setNadAvailable(1);
            m_isConnected = 1;
        } else if (!m_client) {
            trace.info(s_notConnected);
            CASWDownloadCtrlDataContainer *container = swdlContainer();
            container->setNadPresent(0);
            container->setNadPending();
        }
        m_phone->removeNotification(this);
        m_phone->release();
        m_phone = 0;
    }
}

void CSWDLIT::processEvent(const CSGTelephonyDevicePhoneNotificationEvent &event)
{
    CHBTrace trace(&s_traceProcessEvent);
    if (trace.isEnabled(64))
        trace.debug(s_event, m_phone, event.m_type, event.m_id);
    if (m_phone && (event.m_type == 514 || event.m_type == 515)) {
        int result;
        const int &state = m_phone->hardwareStatus(result);
        onHardwareStatusUpdate(state, result);
    }
}
