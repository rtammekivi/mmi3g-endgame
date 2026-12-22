/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceC2ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN18CMostEventReceiverC2Ev=0x080b44a4 _ZN18CMostEventReceiverD2Ev=0x080b43a4 _ZN26CGGdbRoutePositionProviderD2Ev=0x08c98390 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN21CMostRouteDataRequestC1Eh=0x08e2e00c _ZN21CMostRouteDataRequestD1Ev=0x08e2dde0 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN7CHBListI13SGRouteChangeED1Ev=0x08c98fe0 _ZN10SGMrdStateC1Ev=0x08c9908c _ZN7CHBListI13SGRouteChangeE6resizeEiRKS0_=0x08c99674 _ZTV26CGGdbRoutePositionProvider=0x098106e4 _ZTV22CGGdbMostRouteProvider=0x0981069c _ZN22CGGdbMostRouteProviderC1EP20CGGdbRouteControllerh=0x08c99330 _ZN22CGGdbMostRouteProviderD1Ev=0x08c99204 _ZN22CGGdbMostRouteProviderD0Ev=0x08c990e4 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbMostRouteProvider.h"

template <> CHBList<SGRouteChange>::~CHBList();
template <> void CHBList<SGRouteChange>::resize(int n, const SGRouteChange &fill);

class CGMostStarter {
public:
    virtual void slot0();
    virtual void slot1();
    virtual int instance();
};

CGMostStarter *mostStarter() __asm__("FUN_0818228c");

extern const CGnTraceContext traceDestroy __asm__("d_09811a40");
extern const CGnTraceContext traceCreate __asm__("d_09811a58");
extern const CGnTraceContext traceUpdateGdbState __asm__("d_09811ab8");
extern const CGnTraceContext traceGetRouteAdministration __asm__("d_09811ac4");
extern const CGnTraceContext traceAbort __asm__("d_09811adc");
extern const CGnTraceContext traceReset __asm__("d_09811ae8");
extern const CGnTraceContext traceProcessSegmentError __asm__("d_09811af4");
extern const CGnTraceContext traceProcessMrdTimer __asm__("d_09811b18");
extern const char textDestroy[] __asm__("s_098107ac");
extern const char textCreate[] __asm__("s_09810a30");
extern const char textInvalidInstance[] __asm__("s_09810a54");
extern const char textInstanceNotAll[] __asm__("s_09810a7c");
extern const char textCanNotInstantiate[] __asm__("s_09810aa4");
extern const char textProviderNotNull[] __asm__("s_09810ad4");
extern const char textRouteAdministration[] __asm__("s_09811004");
extern const char textGdbJustValid[] __asm__("s_0981101c");
extern const char textCanNotCreateAdministration[] __asm__("s_09811060");
extern const char textStatus[] __asm__("s_098110a4");
extern const char textSameSession[] __asm__("s_09811220");
extern const char textWrongSession[] __asm__("s_09811240");
extern const char textError[] __asm__("s_0981127c");
extern const char textTooManyErrors[] __asm__("s_098112a8");
extern const char textRetryLimit[] __asm__("s_098112dc");
extern const char textTimeOutLimit[] __asm__("s_09811574");
extern const char textTimeout[] __asm__("s_09811588");

enum { InvalidNavId = 255, RetriesPerError = 5, MaximumRetries = 20, MaximumTimeouts = 4 };

void CGGdbMostRouteProvider::destroy(CGGdbMostRouteProvider *&provider)
{
    CGnTraceScope trace(&traceDestroy);
    if (!provider)
        return;
    GN_TRACE(&traceDestroy, GnInfo, (textDestroy, provider->m_navId));
    if (provider)
        delete provider;
    provider = 0;
}

bool CGGdbMostRouteProvider::requestSetPositionUpdateFrequency(unsigned interval)
{
    CGnTraceNull trace;
    m_positionUpdateInterval = interval;
    if (m_isConnected && m_isLocal) {
        CMostPositionUpdateInterval *function = getPositionUpdateInterval(m_proxy);
        function->setInterval(m_positionUpdateInterval);
        function->prepare();
        function->send(0);
    }
    return true;
}

CGGdbMostRouteProvider::~CGGdbMostRouteProvider()
{
    CGnTraceNull trace;
    m_timer.stop();
    m_isConnected = 0;
    m_isOperable = 0;
    if (m_routeAdministration.isValid())
        m_routeAdministration->removeCallback(m_controller->getRouteReceiver());
}

CGGdbMostRouteProvider::CGGdbMostRouteProvider(CGGdbRouteController *controller, unsigned char navId)
    : m_controller(controller), m_navId(navId), m_proxy(CGMostNavigationProxy::create(navId, this, 0)),
      m_routeDataRequest(navId), m_isConnected(0), m_isOperable(0), m_isStatusOperable(0), m_256(0), m_timer(this),
      m_isLocal(navId == mostStarter()->instance())
{
    CGnTraceNull trace;
    m_proxy->connect();
    m_timer.start(3000, -1);
    m_positionUpdateInterval = 250;
}

bool CGGdbMostRouteProvider::create(CGGdbMostRouteProvider *&provider, CGGdbRouteController *controller,
                                    unsigned char navId)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnInfo, (textCreate, navId));
    if (navId == InvalidNavId) {
        GN_ASSERT(&traceCreate, GnError, 138, textInstanceNotAll, (textInvalidInstance));
        return false;
    }
    provider = new CGGdbMostRouteProvider(controller, navId);
    if (!provider) {
        GN_ASSERT(&traceCreate, GnFatal, 147, textProviderNotNull, (textCanNotInstantiate, navId));
        return false;
    }
    return true;
}

void CGGdbMostRouteProvider::updateGdbState()
{
    CGnTraceScope trace(&traceUpdateGdbState);
    CGGdbDatabaseReference gdb = m_controller->m_gdbController->getDatabase(0);
    if (gdb.get() != m_gdb.get()) {
        if (gdb.isValid()) {
            if (m_routeAdministration.isValid())
                reset();
            if (!m_routeAdministration.isValid())
                GN_ASSERT(&traceUpdateGdbState, GnError, 1887, textRouteAdministration, (textGdbJustValid));
            if (!CGGdbRouteAdministration::create(gdb, m_navId, m_routeAdministration)
                || !m_routeAdministration->addCallback(m_controller->getRouteReceiver())) {
                GN_ASSERT(&traceUpdateGdbState, GnError, 1897, textStatus, (textCanNotCreateAdministration, m_navId));
                m_routeAdministration.release();
            } else {
                reset();
                request();
            }
        } else {
            reset();
            m_routeAdministration.release();
        }
        m_gdb = gdb;
    }
}

CGGdbRouteAdministrationReference CGGdbMostRouteProvider::getRouteAdministration(int create)
{
    CGnTraceScope trace(&traceGetRouteAdministration);
    return m_routeAdministration;
}

void CGGdbMostRouteProvider::abort()
{
    CGnTraceScope trace(&traceAbort);
    CGGdbRouteAdministrationReference administration = getRouteAdministration(0);
    if (m_mrd.m_isProcessing && administration.isValid())
        administration->abort(m_mrd.m_key);
    m_mrd.m_isProcessing = 0;
    m_mrd.m_key = SGRouteKey(m_navId);
    m_mrd.m_index = 0;
    m_mrd.m_76 = 0;
    m_mrd.m_handle = 0;
    m_mrd.m_timeouts = 0;
    if (administration.isValid())
        administration->notify();
}

void CGGdbMostRouteProvider::reset()
{
    CGnTraceScope trace(&traceReset);
    CGGdbRouteAdministrationReference administration = getRouteAdministration(0);
    if (administration.isValid()) {
        abort();
        administration->reset();
    }
    m_mrd.m_changes.resize(0, SGRouteChange());
    m_mrd.m_option = 0;
    m_mrd.m_isProcessing = 0;
    m_mrd.m_key = SGRouteKey(m_navId);
    m_mrd.m_index = 0;
    m_mrd.m_76 = 0;
    m_mrd.m_handle = 0;
    m_mrd.m_timeouts = 0;
    m_mrd.m_retries = 0;
}

void CGGdbMostRouteProvider::processSegmentErrorEvent(unsigned handle)
{
    CGnTraceScope trace(&traceProcessSegmentError);
    if (handle != m_mrd.m_handle) {
        GN_ASSERT(&traceProcessSegmentError, GnWarning, 761, textSameSession, (textWrongSession, m_navId));
        return;
    }
    int error = getRouteData(m_proxy)->getError(handle);
    GN_TRACE(&traceProcessSegmentError, GnInfo, (textError, m_navId, error));
    getRouteData(m_proxy)->removeSession(handle);
    if (!m_isOperable)
        return;
    abort();
    m_mrd.m_retries += RetriesPerError;
    if (m_mrd.m_retries > MaximumRetries) {
        GN_ASSERT(&traceProcessSegmentError, GnError, 788, textRetryLimit, (textTooManyErrors, m_navId));
        reset();
    }
    m_mrd.m_isRequestPending = 1;
}

void CGGdbMostRouteProvider::processMrdTimerEvent()
{
    CGnTraceScope trace(&traceProcessMrdTimer);
    if (m_mrd.m_isRequestPending) {
        m_mrd.m_isRequestPending = 0;
        request();
    } else if (m_mrd.m_isProcessing) {
        m_mrd.m_timeouts++;
        if (m_mrd.m_timeouts > MaximumTimeouts) {
            GN_ASSERT(&traceProcessMrdTimer, GnError, 282, textTimeOutLimit, (textTimeout, m_navId));
            abort();
            m_mrd.m_retries += RetriesPerError;
            if (m_mrd.m_retries > MaximumRetries)
                reset();
            request();
        }
    }
}
