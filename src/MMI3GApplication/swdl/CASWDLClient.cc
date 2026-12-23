/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 _ZN18CSGOnOffClientBaseC2EPv=0x08769b10 _ZN19CASWDLTimerListenerC2Ev=0x0808581c _ZN19CASWDLTimerListenerD2Ev=0x080857fc _ZN26CSGMostSubsystemClientBaseC2EPv=0x08dd3444 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN32CHBNetBlockInformationClientBaseC2EPv=0x08de923c _ZN32CHBNetBlockInformationClientBaseD2Ev=0x08de92a8 _ZN18CSGOnOffClientBaseD2Ev=0x08769b7c _ZN26CSGMostSubsystemClientBaseD2Ev=0x08dd34b0 _ZN11CSWDataListC1Eii=0x0865ae90 _ZN11CSWDataListD1Ev=0x0865ae40 _ZN12CASWDLClientC2ERK9CHBStringhi19CASWDLClientOptions=0x086b2828 _ZN12CASWDLClientD2Ev=0x086b26f4 _ZN12CASWDLClientD1Ev=0x086b25c0 _ZN12CASWDLClientD0Ev=0x086b242c _ZTV12CASWDLClient=0x095c4974 _ZN16CASWDLClientBaseC2Ev=0x086c77e4 _ZN16CASWDLClientBaseD2Ev=0x086c77fc _ZN17CASWDLClientProxyC1EP12CASWDLClientii=0x086d0000 _ZN14CASWDLByteListC1Ev=0x08085636 _ZN14CASWDLByteListD1Ev=0x0808588c _ZN17CASWDLVersionListC1Ev=0x08073e7c _ZN17CASWDLVersionListD1Ev=0x0804d504 _ZN23CASWDLModuleDescriptionC1Ei=0x086e4058 _ZN23CASWDLModuleDescriptionD1Ev=0x086e40b8 _ZN23CASWDLModuleDescriptionC1Eii=0x086e4058 _ZN12CASWDLClientC2ERK9CHBStringhiii=0x086b2828 */
#include "CASWDLClient.h"
#include "CHBTrace.h"

class CSWDataList {
public:
    CSWDataList(int capacity, int grow);
    ~CSWDataList();

private:
    char m_0[20];
};

class CASWDLModuleDescription {
public:
    CASWDLModuleDescription(int capacity, int grow);
    ~CASWDLModuleDescription();
    int append(const CSWString &name) __asm__("FUN_086e4294");
    int append(unsigned char type) __asm__("FUN_086e42fc");
    int append(unsigned value) __asm__("FUN_086e4338");
    int copyTo(CSWDataList &list) __asm__("FUN_086e43f0");

private:
    char m_0[24];
};

extern int s_mostStopDisabled __asm__("d_09a3848c");
extern const CHBTraceInfo s_traceDownloadStatus __asm__("d_09ce4eb0");
extern const CHBTraceInfo s_traceCtor __asm__("d_09ce4ec8");
extern const char s_mostSubSystem[] __asm__("s_095c4ed8");
extern const char s_onOffDevCtrl[] __asm__("s_095c4ee8");
extern const char s_baseClass[] __asm__("s_095c4ef8");
extern const char s_baseClassNoMost[] __asm__("s_095c4f04");
extern const CHBTraceInfo s_traceSetErrorInfo __asm__("d_09ce4f10");
extern const CHBTraceInfo s_traceSetRebooting __asm__("d_09ce4f88");
extern const CHBTraceInfo s_traceSetUserInfo __asm__("d_09ce4f34");
extern const CHBTraceInfo s_traceSetProgressBar __asm__("d_09ce4f28");
extern const CHBTraceInfo s_traceSetKeepAlive __asm__("d_09ce4f1c");
extern const CHBTraceInfo s_traceOnDisconnected __asm__("d_09ce4ef8");
extern const CHBTraceInfo s_traceOnMostNetworkStateUpdate __asm__("d_09ce4ee0");
extern const CHBTraceInfo s_traceOnTimer __asm__("d_09ce4ed4");
extern const CHBTraceInfo s_traceOnMostCommunicationStateUpdate __asm__("d_09ce4eec");
extern const CHBTraceInfo s_traceSetDownloadFinished __asm__("d_09ce4f7c");
extern const CHBTraceInfo s_traceOnError __asm__("d_09ce4f94");
extern const CHBTraceInfo s_traceOnDownloading __asm__("d_09ce5000");
extern const CHBTraceInfo s_traceOnDownloadAvailable __asm__("d_09ce500c");
extern const CHBTraceInfo s_traceOnNormalOperationConfirmed __asm__("d_09ce5054");
extern const CHBTraceInfo s_traceDtor __asm__("d_09ce4ebc");
extern const CHBTraceInfo s_traceOpenSystemFile __asm__("d_09ce4f64");
extern const CHBTraceInfo s_traceSendDeviceDescription __asm__("d_09ce4ea4");
extern const CHBTraceInfo s_traceOnDownloadModeEstablishing __asm__("d_09ce5024");
extern const CHBTraceInfo s_traceOnNormalOperation __asm__("d_09ce5060");
extern const CHBTraceInfo s_traceDownloadStatus __asm__("d_09ce4eb0");
extern const CHBTraceInfo s_traceOnDownloadAborting __asm__("d_09ce5048");
extern const char s_onNormalOperation[] __asm__("s_095c4fac");
extern const char s_onNormalOperationConfirmed[] __asm__("s_095c4ea8");
extern const char s_onDownloadAvailable[] __asm__("s_095c4e18");
extern const char s_onDownloadAvailableIgnored[] __asm__("s_095c4e40");
extern const char s_onDownloading[] __asm__("s_095c4dc0");
extern const char s_onDownloadingIgnored[] __asm__("s_095c4de4");
extern const char s_registerAgain[] __asm__("s_095c4d30");
extern const char s_receivedError[] __asm__("s_095c4d6c");
extern const char s_errorIgnored[] __asm__("s_095c4d90");
extern const char s_finished[] __asm__("s_095c4cf4");
extern const char s_finishedNotConnected[] __asm__("s_095c4d04");
extern const char s_commState[] __asm__("s_095c4c38");
extern const char s_mostNotOk[] __asm__("s_095c4c58");
extern const char s_mostStop[] __asm__("s_095c4c80");
extern const char s_mostStopIgnored[] __asm__("s_095c4c98");
extern const char s_mostStopIgnoredState[] __asm__("s_095c4cb8");
extern const char s_mostOk[] __asm__("s_095c4ce0");
extern const char s_networkReady[] __asm__("s_095c4b9c");
extern const char s_networkNotReady[] __asm__("s_095c4bc0");
extern const char s_connectAnyway[] __asm__("s_095c4bf0");
extern const char s_nameAndNumber[] __asm__("s_095c4be8");
extern const char s_descriptionBlocked[] __asm__("s_095c4f18");
extern const char s_lameClient[] __asm__("s_095c4f4c");
extern const char s_lameClientReady[] __asm__("s_095c4f5c");
extern const char s_sendDescription[] __asm__("s_095c4f7c");

CASWDLClient::CASWDLClient(const CHBString &name, unsigned char number, int mode, int flags, int blockSize)
    : CHBNetBlockInformationClientBase((void *)s_mostSubSystem),
      CSGOnOffClientBase((void *)s_onOffDevCtrl),
      CSGMostSubsystemClientBase((void *)s_mostSubSystem),
      m_proxy(new CASWDLClientProxy(this, 0, 0)),
      m_name(name),
      m_number(number),
      m_mode(mode),
      m_flags(flags),
      m_blockSize(blockSize),
      m_handle(0),
      m_fileSize(0),
      m_connected(0),
      m_downloading(0),
      m_confirmed(0),
      m_active(0),
      m_aborting(0),
      m_aborted(0),
      m_pendingError(0),
      m_onOffState(0),
      m_networkDown(1),
      m_blocks(0),
      m_lame(0),
      m_connectTimer(this, name + CHBString(s_baseClass)),
      m_mostTimer(this, name + CHBString(s_baseClassNoMost)),
      m_retries(0),
      m_keepAliveCount(0)
{
    CHBTrace trace(&s_traceCtor);
    CHBNetBlockInformationClientBase::request(0xc0000001, true);
    CSGOnOffClientBase::request(0xc0000008, true);
    CSGMostSubsystemClientBase::request(0xc0000000, true);
}

CASWDLClient::~CASWDLClient()
{
    CHBTrace trace(&s_traceDtor);
    if (m_proxy) {
        delete m_proxy;
        m_proxy = 0;
    }
}

void CASWDLClient::onDisconnected()
{
    CHBTrace trace(&s_traceOnDisconnected);
    if (m_downloading)
        m_active = 1;
    m_connected = 0;
    m_downloading = 0;
    m_confirmed = 0;
}

void CASWDLClient::onNormalOperation()
{
    CHBTrace trace(&s_traceOnNormalOperation);
    if (m_connected) {
        trace.info(s_onNormalOperation, identifier(), downloadStatus());
        sendDeviceDescription(m_blocks);
        m_proxy->reportState(CSWString(m_name), downloadStatus());
    }
}

void CASWDLClient::onNormalOperationConfirmed()
{
    CHBTrace trace(&s_traceOnNormalOperationConfirmed);
    trace.info(s_onNormalOperationConfirmed, identifier(), downloadStatus());
    m_confirmed = 1;
    m_connectTimer.stop();
}

int CASWDLClient::downloadStatus()
{
    CHBTrace trace(&s_traceDownloadStatus);
    if (m_mode == 0)
        return 0;
    if (m_mode == 1)
        return 1;
    if (m_mode == 2)
        return 2;
    return 0;
}

void CASWDLClient::onDownloadAborting()
{
    CHBTrace trace(&s_traceOnDownloadAborting);
    m_aborting = 1;
    if (m_connected)
        m_proxy->reportState(CSWString(m_name), 7);
}

void CASWDLClient::onDownloadModeEstablishing()
{
    CHBTrace trace(&s_traceOnDownloadModeEstablishing);
    if (m_connected) {
        sendDeviceDescription(0);
        m_proxy->reportState(CSWString(m_name), 1);
    }
}

void CASWDLClient::onDownloadAvailable()
{
    CHBTrace trace(&s_traceOnDownloadAvailable);
    if (m_connected) {
        trace.info(s_onDownloadAvailable, identifier(), downloadStatus());
        m_proxy->reportState(CSWString(m_name), 3);
    } else {
        trace.info(s_onDownloadAvailableIgnored, identifier(), downloadStatus());
    }
}

void CASWDLClient::onDownloading()
{
    CHBTrace trace(&s_traceOnDownloading);
    if (m_connected) {
        trace.info(s_onDownloading, identifier(), downloadStatus());
        m_downloading = 1;
        m_proxy->reportDownloading(CSWString(m_name));
    } else {
        trace.info(s_onDownloadingIgnored, identifier(), downloadStatus());
    }
}

void CASWDLClient::onError(unsigned short function)
{
    CHBTrace trace(&s_traceOnError);
    if (!m_confirmed && m_retries < 20) {
        trace.info(s_registerAgain, identifier(), function);
        m_connectTimer.start(500, 20);
        return;
    }
    if (m_downloading) {
        if (function == 35 || function == 36) {
            trace.error(s_receivedError, identifier(), function);
            setErrorInfo(241);
        } else if (function == 32 || function == 33) {
            trace.error(s_receivedError, identifier(), function);
            setErrorInfo(242);
        } else {
            trace.info(s_errorIgnored, identifier(), function);
        }
    }
}

void CASWDLClient::onKeepAlive()
{
    m_keepAliveCount++;
    if (m_keepAliveCount % 50 == 0)
        m_proxy->keepAlive();
}

void CASWDLClient::setDownloadFinished()
{
    CHBTrace trace(&s_traceSetDownloadFinished);
    if (m_connected) {
        trace.info(s_finished, identifier());
        m_downloading = 0;
        m_active = 0;
        m_proxy->reportState(CSWString(m_name), 6);
    } else {
        trace.info(s_finishedNotConnected, identifier());
    }
}

void CASWDLClient::onMostCommunicationStateUpdate(const int &state, const int &result)
{
    CHBTrace trace(&s_traceOnMostCommunicationStateUpdate);
    trace.info(s_commState, identifier(), state, result);
    if (result == 2) {
        if (state == 0) {
            if (!m_confirmed)
                m_mostTimer.start(20000, 1);
            trace.info(s_mostNotOk, identifier(), m_onOffState, m_networkDown);
            if (m_onOffState == 0 && m_networkDown == 0) {
                if (!s_mostStopDisabled) {
                    trace.info(s_mostStop, identifier());
                    onDisconnected();
                } else {
                    trace.info(s_mostStopIgnored, identifier());
                }
            } else {
                trace.info(s_mostStopIgnoredState, identifier(), m_onOffState, m_networkDown);
            }
        } else if (state == 1) {
            m_mostTimer.stop();
            trace.info(s_mostOk, identifier());
            onConnected();
        }
    }
}

void CASWDLClient::onMostNetworkStateUpdate(const int &state, const int &result)
{
    CHBTrace trace(&s_traceOnMostNetworkStateUpdate);
    if (result == 2) {
        bool ready = state == 1 || state == 3;
        if (ready) {
            m_networkDown = 0;
            CSGMostSubsystemClientBase::request(0xc0000000, false);
            trace.info(s_networkReady, state);
        } else {
            trace.info(s_networkNotReady, state);
        }
    }
}

void CASWDLClient::onTimer(const CSWTimer *timer)
{
    CHBTrace trace(&s_traceOnTimer);
    if (m_connectTimer.matches(timer)) {
        if (m_retries >= 20) {
            m_connectTimer.stop();
        } else {
            m_retries++;
            m_proxy->connect();
        }
    } else if (m_mostTimer.matches(timer)) {
        if (!m_confirmed && m_networkDown) {
            trace.info(s_connectAnyway, identifier());
            onConnected();
        }
    }
}

void CASWDLClient::openSystemFile(int module, bool partial)
{
    CHBTrace trace(&s_traceOpenSystemFile);
    if (m_connected) {
        CSWString name(m_modules.entry(module).c_str());
        unsigned char type = m_types.at(module);
        m_proxy->getMetaInfo(CSWString(m_name), name, type, partial ? false : true);
    }
}

void CASWDLClient::setErrorInfo(unsigned char error)
{
    CHBTrace trace(&s_traceSetErrorInfo);
    if (m_connected && m_downloading) {
        m_active = 0;
        m_downloading = 0;
        m_proxy->setError(error);
    } else if (m_active) {
        m_pendingError = error;
    }
}

void CASWDLClient::setUserInfo(int id, const CHBString &text)
{
    CHBTrace trace(&s_traceSetUserInfo);
    if (m_connected)
        m_proxy->setUserInfo(id, CSWString(text));
}

void CASWDLClient::setProgressBar(int percent)
{
    CHBTrace trace(&s_traceSetProgressBar);
    if (m_connected)
        m_proxy->setProgress(percent);
}

void CASWDLClient::setKeepAlive()
{
    CHBTrace trace(&s_traceSetKeepAlive);
    if (m_connected)
        m_proxy->keepAlive();
}

void CASWDLClient::setRebooting()
{
    CHBTrace trace(&s_traceSetRebooting);
    if (m_connected)
        m_proxy->reportState(CSWString(m_name), 5);
}

const char *CASWDLClient::identifier()
{
    CHBString text;
    if (m_number)
        text.format(s_nameAndNumber, m_name.c_str(), m_number);
    else
        text = m_name;
    return text.c_str();
}

void CASWDLClient::sendDeviceDescription(int blocks)
{
    CHBTrace trace(&s_traceSendDeviceDescription);
    if (!m_connected) {
        if (!blocks && m_blocks)
            m_lame = 1;
        m_blocks = blocks;
        trace.info(s_descriptionBlocked, identifier(), m_blocks, m_lame);
        return;
    }
    if (blocks) {
        trace.info(s_lameClient, identifier());
        m_proxy->reportLameClient(CSWString(m_name), m_number, true);
    } else if (m_blocks || m_lame) {
        trace.info(s_lameClientReady, identifier(), m_lame);
        m_proxy->reportLameClient(CSWString(m_name), m_number, false);
        m_lame = 0;
    }
    m_blocks = blocks;
    trace.info(s_sendDescription, identifier(), m_modules.count());
    CASWDLModuleDescription description(m_modules.count(), m_modules.count());
    for (int i = 0; i < m_modules.count(); i++) {
        description.append(CSWString(m_modules.entry(i)));
        description.append(m_types.at(i));
        description.append(m_versions.at(i));
        description.append(m_sizes.at(i));
    }
    CSWDataList list(1, 1);
    description.copyTo(list);
    m_proxy->sendDeviceDescription(CSWString(m_name), m_number, m_flags, 0, m_blockSize,
                                   m_modules.count(), &list);
}
