/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new -fno-builtin */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CDSIShellEventC1Ev=0x087040e0 _ZN14CDSIShellEventD1Ev=0x087040f8 _ZN10CDSIStreamC1Essisii=0x08700b78 _ZN18CDSIServiceAdapterC2EiiPKcS1_ii=0x086fdd74 _ZN18CDSIServiceAdapterD2Ev=0x086fdc78 _ZN28CDSIShellNotificationHandlerC2Ev=0x08705f84 _ZN28CDSIShellNotificationHandlerD2Ev=0x08705fa8 _ZN23CDSIShellRequestHandlerC2Ev=0x08704a58 _ZN23CDSIShellRequestHandlerD2Ev=0x08704a38 _ZN11CDSIShellSAC1Eiii=0x08704a7c _ZN11CDSIShellSAD0Ev=0x087052d4 _ZTV11CDSIShellSA=0x095d6ad0 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
#include "CDSIShellSA.h"

extern const CHBTraceInfo s_processServiceNotification __asm__("d_09cf6238");
extern const CHBTraceInfo s_processRequestStream __asm__("d_09cf6244");
extern const CHBTraceInfo s_processProxyEvent __asm__("d_09cf625c");
extern const CHBTraceInfo s_setAllAsyncResponseNotifications __asm__("d_09cf6280");
extern const CHBTraceInfo s_clearNotification __asm__("d_09cf628c");
extern const CHBTraceInfo s_createProxy __asm__("d_09cf62bc");
extern const CHBTraceInfo s_constructor __asm__("d_09cf62c8");
extern const char s_serviceName[] __asm__("s_095d709c");
extern const char s_version[] __asm__("s_095d7090");
extern const char s_created[] __asm__("s_095d70a8");
extern const char s_file[] __asm__("s_095d6bc8");
extern const char s_cleared[] __asm__("s_095d6bf8");
extern const char s_clearSkipped[] __asm__("s_095d6c08");
extern const char s_settingResponses[] __asm__("s_095d6c20");
extern const char s_startComponent[] __asm__("s_095d6c9c");
extern const char s_stopComponent[] __asm__("s_095d6c7c");
extern const char s_componentState[] __asm__("s_095d6cbc");
extern const char s_unknown[] __asm__("s_095d6d38");
extern const char s_requestStartComponent[] __asm__("s_095d6cdc");
extern const char s_requestStopComponent[] __asm__("s_095d6d1c");
extern const char s_responseComponentState[] __asm__("s_095d6cfc");
extern const char s_exceptionActive[] __asm__("s_095d6d3c");
extern const char s_fatalException[] __asm__("s_095d6d74");
extern const char s_exceptionIgnored[] __asm__("s_095d6da8");
extern const char s_resultOk[] __asm__("s_095d6dd4");
extern const char s_resultInvalid[] __asm__("s_095d6df4");
extern const char s_responseError[] __asm__("s_095d6e18");
extern const char s_responseErrorText[] __asm__("s_095d6e48");
extern const char s_resultDataOk[] __asm__("s_095d6e70");
extern const char s_resultDataInvalid[] __asm__("s_095d6e94");
extern const char s_resultRequestError[] __asm__("s_095d6ebc");
extern const char s_requestError[] __asm__("s_095d6ee8");
extern const char s_requestErrorText[] __asm__("s_095d6f18");
extern const char s_resultRequestBusy[] __asm__("s_095d6f38");
extern const char s_requestBusy[] __asm__("s_095d6f60");
extern const char s_requestBusyText[] __asm__("s_095d6f8c");
extern const char s_resultUnknown[] __asm__("s_095d6fb4");
extern const char s_response[] __asm__("s_095d702c");
extern const char s_notificationIgnored[] __asm__("s_095d7064");
extern const char s_requestIgnored[] __asm__("s_095d70d8");

enum { RQST_START_COMPONENT = 1000, RQST_STOP_COMPONENT = 1001, RPST_COMPONENT_STATE = 2000 };
enum { REQUEST_START_COMPONENT = 0, REQUEST_STOP_COMPONENT = 1, RESPONSE_COMPONENT_STATE = (int)0x80000000 };
enum {
    RESULT_OK = 512,
    RESULT_INVALID,
    RESULT_DATA_OK,
    RESULT_DATA_INVALID,
    RESULT_REQUEST_ERROR,
    RESULT_REQUEST_BUSY
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");
int streamTime() __asm__("FUN_08700ad0");
void decodeInt16(CDSIStream *stream, void *value) __asm__("FUN_086fcf04");
void decodeInt32(CDSIStream *stream, void *value) __asm__("FUN_086fcf34");
void decodeString(CDSIStream *stream, void *value) __asm__("FUN_08703df4");

CDSIShellSA::CDSIShellSA(int instance, int queue, int worker)
    : CDSIServiceAdapter(2000, instance, s_serviceName, s_version, queue, worker), m_proxy(0)
{
    CHBTrace trace(&s_constructor);
    trace.info(s_created, name());
}

CDSIShellSA::~CDSIShellSA()
{
}

void CDSIShellSA::createProxy()
{
    CHBTrace trace(&s_createProxy);
    m_proxy = CDSIShellProxy::create(instance());
    connect();
}

void CDSIShellSA::clearNotification(int id)
{
    CHBTrace trace(&s_clearNotification);
    if (!m_proxy)
        hbAssertFailed(135, s_file);
    if (!skipNotification(id, false)) {
        m_proxy->clearNotification(id, this);
        trace.info(s_cleared, name(), updateName(id));
    } else {
        trace.info(s_clearSkipped, name(), updateName(id));
    }
}

void CDSIShellSA::setAllAsyncResponseNotifications()
{
    CHBTrace trace(&s_setAllAsyncResponseNotifications);
    trace.info(s_settingResponses, name());
    setNotification(RESPONSE_COMPONENT_STATE);
}

const char *CDSIShellSA::idName(int id, bool request) const
{
    if (request) {
        switch (id) {
        case RQST_START_COMPONENT:
            return s_startComponent;
        case RQST_STOP_COMPONENT:
            return s_stopComponent;
        case RPST_COMPONENT_STATE:
            return s_componentState;
        }
    } else {
        switch (id) {
        case REQUEST_START_COMPONENT:
            return s_requestStartComponent;
        case REQUEST_STOP_COMPONENT:
            return s_requestStopComponent;
        case RESPONSE_COMPONENT_STATE:
            return s_responseComponentState;
        }
    }
    g_dsiError.set(8);
    return s_unknown;
}

int CDSIShellSA::idKind(int id, bool request) const
{
    if (request) {
        switch (id) {
        case RQST_START_COMPONENT:
            return 1;
        case RQST_STOP_COMPONENT:
            return 1;
        case RPST_COMPONENT_STATE:
            return 2;
        }
    } else {
        switch (id) {
        case REQUEST_START_COMPONENT:
            return 1;
        case REQUEST_STOP_COMPONENT:
            return 1;
        case RESPONSE_COMPONENT_STATE:
            return 2;
        }
    }
    g_dsiError.set(8);
    return -1;
}

int CDSIShellSA::mapId(int id, bool request) const
{
    int mapped;
    if (request) {
        switch (id) {
        case RQST_START_COMPONENT:
            mapped = REQUEST_START_COMPONENT;
            return mapped;
        case RQST_STOP_COMPONENT:
            mapped = REQUEST_STOP_COMPONENT;
            return mapped;
        case RPST_COMPONENT_STATE:
            mapped = RESPONSE_COMPONENT_STATE;
            return mapped;
        }
    } else {
        switch (id) {
        case REQUEST_START_COMPONENT:
            return RQST_START_COMPONENT;
        case REQUEST_STOP_COMPONENT:
            return RQST_STOP_COMPONENT;
        case RESPONSE_COMPONENT_STATE:
            return RPST_COMPONENT_STATE;
        }
    }
    g_dsiError.set(8);
    return -1;
}

void CDSIShellSA::processProxyEvent(const CDSIProxyEvent *event)
{
    CHBTrace trace(&s_processProxyEvent);
    const CDSIProxyResult &status = event->m_status;
    int id = event->m_id;
    if (trace.isEnabled(8) && g_dsiError.get() != -1) {
        trace.warning(s_exceptionActive, name());
        if (config()->m_fatalExceptions) {
            hbFatalError(313, s_file, s_fatalException);
        } else {
            trace.info(s_exceptionIgnored);
            g_dsiError.clear();
        }
    }
    int result = status.m_result;
    if (result == RESULT_OK) {
        trace.info(s_resultOk, name(), updateName(id));
        processServiceNotification(id);
    } else if (result == RESULT_INVALID) {
        trace.info(s_resultInvalid, name(), updateName(id));
        int sequence = requestSequence(id);
        if (g_dsiError.get() != -1)
            return;
        trace.info(s_responseError, name(), updateName(id));
        if (!sendError(6, CHBString(s_responseErrorText), sequence))
            hbAssertFailed(333, s_file);
    } else if (result == RESULT_DATA_OK) {
        trace.info(s_resultDataOk, name(), updateName(id));
        processServiceNotification(id);
    } else if (result == RESULT_DATA_INVALID) {
        trace.info(s_resultDataInvalid, name(), updateName(id));
        processServiceNotification(id);
    } else if (result == RESULT_REQUEST_ERROR) {
        trace.info(s_resultRequestError, name(), updateName(id));
        int sequence = requestSequence(id);
        if (g_dsiError.get() != -1)
            return;
        trace.info(s_requestError, name(), updateName(id));
        if (!sendError(5, CHBString(s_requestErrorText), sequence))
            hbAssertFailed(350, s_file);
    } else if (result == RESULT_REQUEST_BUSY) {
        trace.info(s_resultRequestBusy, name(), updateName(id));
        int sequence = requestSequence(id);
        if (g_dsiError.get() != -1)
            return;
        trace.info(s_requestBusy, name(), updateName(id));
        if (!sendError(4, CHBString(s_requestBusyText), sequence))
            hbAssertFailed(359, s_file);
    } else {
        trace.error(s_resultUnknown, name(), updateName(id));
    }
}

void CDSIShellSA::processServiceNotification(int id)
{
    CHBTrace trace(&s_processServiceNotification);
    if (!m_proxy)
        hbAssertFailed(463, s_file);
    CDSIStream *stream;
    int client;
    int size;
    int time;
    size = notificationSize(id);
    client = clientId();
    time = streamTime();
    stream = new CDSIStream(2000, client, 0, 0, time, size);
    if (!stream)
        hbAssertFailed(472, s_file);
    if (id == RESPONSE_COMPONENT_STATE) {
        trace.info(s_response, name(), RPST_COMPONENT_STATE);
        stream->setType(4, RPST_COMPONENT_STATE);
        stream->putInt16(m_proxy->component());
        if (g_dsiError.get() != -1)
            goto exception;
        stream->putInt32(m_proxy->state());
        if (g_dsiError.get() != -1)
            goto exception;
        stream->putInt32(m_proxy->result());
        if (g_dsiError.get() != -1)
            goto exception;
    } else {
        trace.error(s_notificationIgnored, name(), id);
        goto cleanup;
    }
    if (!stream)
        hbAssertFailed(511, s_file);
    if (!sendStream(stream))
        hbAssertFailed(513, s_file);
    return;
exception:
    if (g_dsiError.get() == -1)
        hbAssertFailed(520, s_file);
cleanup:
    delete stream;
}

bool CDSIShellSA::processRequestStream(CDSIStream *stream)
{
    CHBTrace trace(&s_processRequestStream);
    if (!stream)
        hbAssertFailed(408, s_file);
    short type = stream->type();
    CDSIShellEvent event;
    event.m_clientId = clientId();
    event.m_type = type;
    if (type == RQST_START_COMPONENT) {
        decodeInt16(stream, &event.m_startParams[0]);
        if (g_dsiError.get() != -1)
            return false;
        decodeInt32(stream, &event.m_startParams[1]);
        if (g_dsiError.get() != -1)
            return false;
        decodeString(stream, &event.m_startParams[2]);
        if (g_dsiError.get() != -1)
            return false;
    } else if (type == RQST_STOP_COMPONENT) {
        decodeInt16(stream, &event.m_stopParams[0]);
        if (g_dsiError.get() != -1)
            return false;
        decodeInt32(stream, &event.m_stopParams[1]);
        if (g_dsiError.get() != -1)
            return false;
    } else {
        trace.error(s_requestIgnored, name(), type);
        return false;
    }
    event.post();
    return true;
}
