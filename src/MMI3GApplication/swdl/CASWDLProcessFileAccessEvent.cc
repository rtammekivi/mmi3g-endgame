/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringC1ERKS_=0x08609b84 _ZN9CSWStringD1Ev=0x08609ae0 _ZN22CASWDLFileAccessClientC2Ev=0x086a9c24 _ZN22CASWDLFileAccessClientD2Ev=0x086a9a98 _ZN23CASWDLFileAccessRequestC1Ev=0x086d0274 _ZN23CASWDLFileAccessRequestD1Ev=0x086d03bc _ZTV28CASWDLProcessFileAccessEvent=0x095c1c60 _ZN28CASWDLProcessFileAccessEventC1EP23CASWDLFileAccessHandler=0x086a9c48 _ZN28CASWDLProcessFileAccessEventD1Ev=0x086a9b80 _ZN28CASWDLProcessFileAccessEventD0Ev=0x086a9ac4 */
#include "CASWDLProcessFileAccessEvent.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"

CASWDownloadCtrlDataContainer *swdlContainer() __asm__("FUN_08681224");
void attachClient(CASWDLFileAccessClient *client) __asm__("FUN_086a92f0");
void detachClient(CASWDLFileAccessClient *client) __asm__("FUN_086a930c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo s_trace __asm__("d_09ce4be4");
extern const CHBTraceInfo s_traceBook __asm__("d_09ce4bd8");
extern const CHBTraceInfo s_traceDtor __asm__("d_09ce4bf0");
extern const CHBTraceInfo s_traceCtor __asm__("d_09ce4bfc");

extern const char s_timerName[] __asm__("s_095c1e18");
extern const char s_waiting[] __asm__("s_095c1ca0");
extern const char s_waited[] __asm__("s_095c1cb4");
extern const char s_file[] __asm__("s_095c1ccc");
extern const char s_oldEvent[] __asm__("s_095c1cf0");
extern const char s_currentCall[] __asm__("s_095c1d24");
extern const char s_wasFaster3[] __asm__("s_095c1d54");
extern const char s_type[] __asm__("s_095c1d70");
extern const char s_booked[] __asm__("s_095c1d84");
extern const char s_wasFaster[] __asm__("s_095c1d94");
extern const char s_openTimeout[] __asm__("s_095c1db0");
extern const char s_readTimeout[] __asm__("s_095c1de4");
extern const char s_empty[] __asm__("d_095c1e14");

class CSWFileAccessQueue {
public:
    void next() __asm__("FUN_0869b6b0");
};

CASWDLProcessFileAccessEvent::CASWDLProcessFileAccessEvent(CASWDLFileAccessHandler *handler)
    : m_handler(handler), m_thread(CSWThreadId::None), m_finished(0), m_queue(0), m_timer(this, CHBString(s_timerName))
{
    CHBTrace trace(&s_traceCtor);
    attachClient(this);
}

CASWDLProcessFileAccessEvent::~CASWDLProcessFileAccessEvent()
{
    CHBTrace trace(&s_traceDtor);
    detachClient(this);
    if (static_cast<unsigned short>(m_thread) != CSWThreadId::None) {
        joinThread(m_thread);
        m_thread = CSWThreadId::None;
    }
}

void CASWDLProcessFileAccessEvent::processInfo(CASWDLFileAccessEvent *event)
{
    CASWDLFileAccessData *data = &event->data();
    int kind = data->kind();
    int file = data->file();
    m_handler->onInfo(kind, file, data->m_callId);
}

void CASWDLProcessFileAccessEvent::processResult(CASWDLFileAccessEvent *event)
{
    CASWDLFileAccessData *data = &event->data();
    int type = data->type();
    int result = data->result();
    int size = data->m_size;
    CSWString name(event->data().m_name);
    int callId = data->m_callId;
    switch (type) {
    case 5:
        if (result == 8)
            m_handler->onResult(0, callId, size, name);
        else
            m_handler->onResult(4, callId, size, name);
        break;
    case 2:
        switch (result) {
        case 8:
            m_handler->onResult(2, callId, size, name);
            break;
        case 9:
            m_handler->onResult(3, callId, size, name);
            break;
        case 0:
            m_handler->onResult(4, callId, size, name);
            break;
        default:
            m_handler->onResult(5, callId, size, name);
            break;
        }
        break;
    case 4:
        if (result == 8)
            m_handler->onResult(6, callId, size, name);
        else
            m_handler->onResult(7, callId, size, name);
        break;
    default:
        switch (result) {
        case 1:
            m_handler->onResult(8, callId, size, name);
            break;
        case 2:
            m_handler->onResult(9, callId, size, name);
            break;
        case 4:
            m_handler->onResult(10, callId, size, name);
            break;
        case 11:
            m_handler->onResult(11, callId, size, name);
            break;
        case 5:
            m_handler->onResult(12, callId, size, name);
            break;
        case 6:
            m_handler->onResult(13, callId, size, name);
            break;
        case 7:
            m_handler->onResult(14, callId, size, name);
            break;
        default:
            m_handler->onResult(15, callId, size, name);
            break;
        }
        break;
    }
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    int kind = event->data().kind();
    int file = container->controller()->fileOf(kind);
    m_handler->setCallId(0, file);
}

void CASWDLProcessFileAccessEvent::onEvent(CASWDLFileAccessEvent *event)
{
    CHBTrace trace(&s_trace);
    trace.info(s_waiting, static_cast<unsigned short>(m_thread));
    int faster = 0;
    if (static_cast<unsigned short>(m_thread) != CSWThreadId::None) {
        m_timer.stop();
        joinThread(m_thread);
        trace.info(s_waited, static_cast<unsigned short>(m_thread));
        m_thread = CSWThreadId::None;
        if (!m_queue)
            hbAssertFailed(63, s_file);
        m_queue->next();
    } else {
        faster = 1;
    }
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    int kind = event->data().kind();
    int file = container->controller()->fileOf(kind);
    int callId = m_handler->callId(file);
    if (file == -1 && callId != event->data().m_callId && event->data().type() != 7 && event->data().type() != 3) {
        trace.info(s_oldEvent);
        if (trace.isEnabled(64))
            trace.debug(s_currentCall, callId, event->data().callId(), event->data().type());
        return;
    }
    if (faster) {
        trace.info(s_wasFaster3);
        m_finished = 1;
    }
    if (trace.isEnabled(64))
        trace.debug(s_type, event->data().type());
    switch (static_cast<unsigned>(event->data().type())) {
    case 6:
        m_handler->setCallId(0, file);
        processOpen(event);
        break;
    case 1:
        m_handler->setCallId(0, file);
        processInfo(event);
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        m_handler->setCallId(0, file);
        processResult(event);
        break;
    }
}

void CASWDLProcessFileAccessEvent::setWaitForThread(unsigned short thread, const CASWDLFileAccessRequest &request)
{
    CHBTrace trace(&s_traceBook);
    if (!m_finished) {
        m_timer.start(30000, 1);
        m_thread = thread;
        m_request = request;
        trace.info(s_booked, static_cast<unsigned short>(m_thread));
    } else {
        trace.info(s_wasFaster);
        joinThread(thread);
        if (m_thread != CSWThreadId::None)
            hbAssertFailed(157, s_file);
        m_finished = 0;
        if (!m_queue)
            hbAssertFailed(159, s_file);
        m_queue->next();
    }
}

void CASWDLProcessFileAccessEvent::onTimeout(const CSWTimer *timer)
{
    CHBTrace trace(&s_trace);
    if (m_timer.matches(timer)) {
        if (m_request.m_type == 1) {
            if (trace.isEnabled(64))
                trace.debug(s_openTimeout, m_request.m_path.c_str(), m_request.m_handle);
            m_handler->onResult(17, m_request.m_callId, 0, CSWString(m_request.m_path));
        } else {
            if (m_request.m_type != 2)
                hbAssertFailed(181, s_file);
            trace.info(s_readTimeout, m_request.m_handle);
            m_handler->onResult(18, m_request.m_callId, 0, CSWString(s_empty));
        }
    }
}

bool CASWDLProcessFileAccessEvent::cancel(int handle)
{
    if (m_request.m_handle == handle) {
        m_timer.stop();
        if (static_cast<unsigned short>(m_thread) != CSWThreadId::None) {
            joinThread(m_thread);
            m_thread = CSWThreadId::None;
            m_finished = 0;
            return true;
        }
    }
    return false;
}
