/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV10CDiagnosis=0x0996f0bc _ZN10CDiagnosisD1Ev=0x08fd3838 _ZN10CDiagnosisD0Ev=0x08fd3894 _ZN17CDiagDataListenerD2Ev=0x08fd3364 _ZN14CDiagTransportD2Ev=0x08fd3318 _ZThn4_N10CDiagnosisD1Ev=0x08fd382c _ZThn4_N10CDiagnosisD0Ev=0x08fd3888 _ZThn4_N10CDiagnosis11sendRequestEiiisP15CDiagParametersi=0x08fd35ac _ZThn4_N10CDiagnosis9sendReplyEiiiiP15CDiagParametersRS1_=0x08fd3620 _ZN10CDiagnosis11sendRequestEiiisP15CDiagParametersi=0x08fd35b8 _ZN10CDiagnosis9sendReplyEiiiiP15CDiagParametersRS1_=0x08fd362c _ZN11CDiagConfigC1EPKcS1_=0x08fd9874 _ZN12CDiagMessageC1EiiiiiP15CDiagParameters=0x08fd716c _ZN12CDiagMessageC1EiiiiP15CDiagParametersi=0x08fd716c _ZN12CDiagMessageC1EiiisiP15CDiagParameters=0x08fd716c */
#include "CDiagnosis.h"
#include "diagLog.h"
#include "diagNames.h"

extern "C" {
unsigned clock() __asm__("FUN_0804cccc");
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");
}

extern const char *configFileName __asm__("d_09a5cb9c");
extern const char *logFileName __asm__("d_09a5cb98");
extern unsigned startDuration __asm__("d_09a5cba8");

enum {
    CLOCKS_PER_SECOND = 1000000,
    HEADER_SIZE = 2
};

extern const char sNoOwnerAvailable[] __asm__("s_0996f1bc");
extern const char sDiagnosisStartedDF[] __asm__("s_0996f1d0");
extern const char sSystem[] __asm__("s_0996f1ec");
extern const char sNoParameters[] __asm__("s_0996f1f8");
extern const char sProjComCmdDIdD0x[] __asm__("s_0996f208");
extern const char sFalse[] __asm__("s_0996f238");
extern const char sTrue[] __asm__("s_0996f240");
extern const char sProjComResult[] __asm__("s_0996f248");
extern const char sExternChD[] __asm__("s_0996f26c");
extern const char sSystem2[] __asm__("s_0996f2e0");

void CDiagnosis::start(CDiagOwner *owner, const char *fallbackConfig)
{
    m_owner = owner;
    if (!owner) {
        hbPrintf(sNoOwnerAvailable);
        return;
    }
    configFileName = owner->configFile();
    logFileName = m_owner->logFile();
    CDiagWrapper::instance()->setTransport(this);
    CDiagOwner::setInstance(m_owner);
    CDiagOwner::setBlockSource(m_owner);
    unsigned begin = clock();
    m_config = new CDiagConfig(m_owner->configFile(), fallbackConfig);
    double seconds = (double)(clock() - begin) / CLOCKS_PER_SECOND;
    m_config->setListener(this);
    if (!m_config->isValid())
        m_isStarted = 0;
    if (!m_config->start())
        m_isStarted = 0;
    startDuration = (unsigned)(seconds * 1000);
    hbPrintf(sDiagnosisStartedDF, m_isStarted, seconds);
}

void CDiagnosis::sendRequest(int operation, int scope, int id, short subIndex, CDiagParameters *parameters, int type)
{
    CDiagMessage message(operation, scope, id, subIndex, type, parameters);
    diagLogMessage(sSystem, &message);
    diagRecord(DIAG_EVENT_SYSTEM_OUT, id, 0);
    if (m_owner)
        m_owner->onMessage(&message);
}

int CDiagnosis::sendReply(int operation, int scope, int id, int subIndex, CDiagParameters *parameters,
    CDiagParameters *&result)
{
    if (!m_owner)
        return 0;
    if (diagTraceMode) {
        diagPrintTime();
        diagPrint(sProjComCmdDIdD0x, diagOperationName(operation), operation, scope, id,
            subIndex, parameters ? parameters->toString() : sNoParameters);
    }
    int isDone = m_owner->sendReply(operation, scope, id, subIndex, parameters, result);
    if (diagTraceMode) {
        diagPrintTime();
        diagPrint(sProjComResult, !isDone ? sFalse : sTrue,
            result ? result->toString() : sNoParameters);
    }
    return isDone;
}

void CDiagnosis::onExternData(int size, const unsigned char *data, int isNotification,
    const unsigned char *header, unsigned char channel)
{
    int id = 0;
    if (m_owner) {
        diagLogBytes(sExternChD, size, data, channel);
        if ((data && size > HEADER_SIZE) != 0)
            id = data[0] << 16 | data[1] << 8 | data[2];
        diagRecord(DIAG_EVENT_EXTERN_OUT, id, 0);
        diagPrintRecords();
        m_owner->onExternData(size, data, isNotification, header, channel);
    }
}

CDiagnosis::~CDiagnosis()
{
    delete m_config;
}

void CDiagnosis::onMessage(const CDiagMessage *message)
{
    diagUpdateLevels();
    diagLogMessage(sSystem2, message);
    diagRecord(DIAG_EVENT_SYSTEM_IN, message ? message->id() : 0, 0);
    if (!message)
        return;
    CDiagWrapper::instance()->receive(message->scope(), message->id(), message->index(), message->operation(),
        message->parameters(), 0, message->data());
}
