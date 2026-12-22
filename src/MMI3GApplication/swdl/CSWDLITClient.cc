/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CSWTimerC1EP19CASWDLTimerListenerRK9CHBString=0x086ed008 _ZN8CSWTimerD1Ev=0x086ed054 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN12CASWDLClientC2ERK9CHBStringhiii=0x086b2828 _ZN12CASWDLClientD2Ev=0x086b26f4 _ZN14CASWDLByteListC1Ev=0x08085636 _ZN14CASWDLByteListD1Ev=0x0808588c _ZN17CASWDLVersionListC1Ev=0x08073e7c _ZN17CASWDLVersionListD1Ev=0x0804d504 _ZN14CASWDLByteListC1Ei=0x081b5dbc _ZN36CSGTelephonyDeviceSWUpdateClientBaseC2EPv=0x08fe2a20 _ZN36CSGTelephonyDeviceSWUpdateClientBaseD2Ev=0x08fe2a8c _ZN30CSGVersionInfoClientClientBaseC2EPv=0x08fb9404 _ZN30CSGVersionInfoClientClientBaseD2Ev=0x08fb9470 _ZN24CSPSwdlDevCtrlClientBaseC2EPv=0x086c070c _ZN24CSPSwdlDevCtrlClientBaseD2Ev=0x086c0778 _ZN13CSWDLITClientC1Ei=0x086ad278 _ZN13CSWDLITClientD0Ev=0x086adfa0 _ZN13CSWDLITClientD1Ev=0x086ae194 _ZTV13CSWDLITClient=0x095c2ea4 */
#include "CSWDLITClient.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"
#include "CSWFile.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CSWString s_clientName __asm__("d_09ce4d08");
extern const CSWString s_hwVersionPath __asm__("d_09ce4d14");
extern const CHBTraceInfo s_traceOnTimer __asm__("d_09ce4d2c");
extern const CHBTraceInfo s_traceResponseInvalid __asm__("d_09ce4d50");
extern const CHBTraceInfo s_traceSaveHwVersion __asm__("d_09ce4d80");
extern const CHBTraceInfo s_traceResponseUpdateFinished __asm__("d_09ce4d8c");
extern const CHBTraceInfo s_traceResponseTransferData __asm__("d_09ce4d98");
extern const CHBTraceInfo s_traceTransferData __asm__("d_09ce4da4");
extern const CHBTraceInfo s_traceResponseStartUpdate __asm__("d_09ce4dbc");
extern const CHBTraceInfo s_traceOnSystemFileOpened __asm__("d_09ce4dc8");
extern const CHBTraceInfo s_traceRequestDownload __asm__("d_09ce4dd4");
extern const CHBTraceInfo s_traceDtor __asm__("d_09ce4de0");
extern const CHBTraceInfo s_traceCtor __asm__("d_09ce4dec");
extern const char s_file[] __asm__("s_095c3264");
extern const char s_nadPhone[] __asm__("s_095c3278");
extern const char s_presCtrl[] __asm__("s_095c3284");
extern const char s_timerName[] __asm__("s_095c32a0");
extern const char s_versionTimerName[] __asm__("s_095c32a8");
extern const char s_prefix[] __asm__("s_095c32b8");
extern const char s_created[] __asm__("s_095c32c4");
extern const char s_gotDescription[] __asm__("s_095c32f8");
extern const char s_onFileOpened[] __asm__("s_095c331c");
extern const char s_callStartUpdate[] __asm__("s_095c3348");
extern const char s_noText[] __asm__("d_095c3368");
extern const char s_updateFinishedOk[] __asm__("s_095c338c");
extern const char s_updateFinishedFailed[] __asm__("s_095c33b0");
extern const char s_givingUp[] __asm__("s_095c33f8");
extern const char s_retryByTimer[] __asm__("s_095c341c");
extern const char s_openFailed[] __asm__("s_095c34dc");
extern const char s_saveFailed[] __asm__("s_095c34fc");
extern const char s_saved[] __asm__("s_095c3520");
extern const char s_notSaved[] __asm__("s_095c353c");
extern const char s_zeroNotSaved[] __asm__("s_095c3588");
extern const char s_startUpdate[] __asm__("s_095c35c0");
extern const char s_waitForOpen[] __asm__("s_095c35f4");
extern const char s_startUpdateFailed[] __asm__("s_095c360c");
extern const char s_cancelTransfer[] __asm__("s_095c3638");
extern const char s_dataSize[] __asm__("s_095c3664");
extern const char s_dataPosition[] __asm__("s_095c3680");
extern const char s_blockSize[] __asm__("s_095c369c");
extern const char s_cachePosition[] __asm__("s_095c36b8");
extern const char s_space[] __asm__("s_095c36d4");
extern const char s_fromCache[] __asm__("s_095c36d8");
extern const char s_callTransferData[] __asm__("s_095c36f4");
extern const char s_useLastBytes[] __asm__("s_095c3710");
extern const char s_transferLastBytes[] __asm__("s_095c3744");
extern const char s_finished[] __asm__("s_095c3770");
extern const char s_transferOk[] __asm__("s_095c3788");
extern const char s_transferFailed[] __asm__("s_095c37a8");
extern const char s_nad[] __asm__("s_095c37d4");

static inline int isTransferState(int state)
{
    return state == 5 || state == 1;
}

CSWDLITClient::CSWDLITClient(int isNadAvailable)
    : CASWDLClient(CHBString(s_clientName.c_str()), 0, 0, 0, 512),
      CSGTelephonyDeviceSWUpdateClientBase((void *)s_nadPhone),
      CSGVersionInfoClientClientBase((void *)s_nadPhone),
      CSPSwdlDevCtrlClientBase((void *)s_presCtrl),
      m_transferSize(0),
      m_block(0),
      m_data(0),
      m_requestedPosition(0),
      m_dataPosition(0),
      m_dataSize(0),
      m_cachePosition(0),
      m_transferred(0),
      m_hasVersions(0),
      m_timer(this, CHBString(s_timerName)),
      m_versionTimer(this, CHBString(s_versionTimerName)),
      m_isDelayed(0),
      m_swVersion(0),
      m_hwVersion(0),
      m_isSavePending(0),
      m_state(0),
      m_isAborting(0),
      m_abortError(0),
      m_isOpening(0),
      m_isTransferring(0)
{
    CHBTrace trace(&s_traceCtor);
    trace.info(s_created, s_prefix, isNadAvailable);
    sendDeviceDescription(1);
    CSPSwdlDevCtrlClientBase::request(0xc0000000, true);
    if (isNadAvailable)
        m_versionTimer.start(1000, 50);
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    if (!container)
        hbAssertFailed(182, s_file);
    container->setNadPresent(1);
}

CSWDLITClient::~CSWDLITClient()
{
    CHBTrace trace(&s_traceDtor);
    if (m_block) {
        delete m_block;
        m_block = 0;
    }
}

extern const CHBTraceInfo s_traceResponseVersionList __asm__("d_09ce4d5c");
extern const char s_versionInfo[] __asm__("s_095c37d8");
extern const char s_nadPhoneSw[] __asm__("s_095c3808");
extern const char s_nadSwVersion[] __asm__("s_095c3814");
extern const char s_majorMinor[] __asm__("s_095c3828");
extern const char s_nadPhoneHw[] __asm__("s_095c3830");
extern const char s_nadHwVersion[] __asm__("s_095c383c");
extern const char s_number[] __asm__("s_095c3850");
extern const char s_openPersistenceFailed[] __asm__("s_095c3854");
extern const char s_readPersistenceFailed[] __asm__("s_095c3890");
extern const char s_hwVersionNow[] __asm__("s_095c38b4");
extern const char s_hwVersionStillZero[] __asm__("s_095c38d8");
extern const char s_settingVersions[] __asm__("s_095c3930");

void CSWDLITClient::requestDownload()
{
    CHBTrace trace(&s_traceRequestDownload);
    trace.info(s_gotDescription, s_prefix, m_active, m_state);
    if (!m_active || m_state <= 3) {
        openSystemFile(0, true);
        m_isOpening = 1;
    } else {
        switch (m_state) {
        case 5:
            break;
        case 6:
            CASWDLClient::setDownloadFinished();
            break;
        default:
            hbAssertFailed(218, s_file);
        }
    }
}

void CSWDLITClient::onSystemFileOpened(unsigned char handle, int size)
{
    CHBTrace trace(&s_traceOnSystemFileOpened);
    trace.info(s_onFileOpened, s_prefix, m_active, m_state, m_fileSize);
    CASWDLClient::onSystemFileOpened(handle, size);
    m_isOpening = 0;
    if (!m_active || m_state <= 0) {
        trace.info(s_callStartUpdate, s_prefix, m_fileSize);
        requestStartUpdate(m_fileSize);
        setUserInfo(0, CHBString(s_noText));
        m_state = 1;
    } else if (!isTransferState(m_state)) {
        getBlock(m_requestedPosition);
    }
    setUserInfo(0, CHBString(s_noText));
}

void CSWDLITClient::responseUpdateFinished(const int &result)
{
    CHBTrace trace(&s_traceResponseUpdateFinished);
    if (m_isAborting) {
        m_isAborting = 0;
        m_state = 0;
        setErrorInfo(m_abortError);
        return;
    }
    if (result == 0) {
        trace.error(s_updateFinishedOk);
        m_state = 6;
        if (m_downloading)
            CASWDLClient::setDownloadFinished();
    } else {
        trace.error(s_updateFinishedFailed, result);
        abortUpdate(errorOf(result) - 94);
    }
}

void CSWDLITClient::responseInvalidVersion(int id)
{
    CHBTrace trace(&s_traceResponseInvalid);
    if (m_versionTimer.remaining() == 0) {
        trace.error(s_givingUp, id);
        sendDeviceDescription(0);
        if (!m_hasVersions)
            m_hasVersions = 1;
        else
            CASWDLClient::onStartApplication();
    } else {
        trace.warning(s_retryByTimer, id);
    }
}

bool CSWDLITClient::saveHwVersion()
{
    CHBTrace trace(&s_traceSaveHwVersion);
    if (m_hwVersion) {
        swdlContainer()->setNadHwVersion(m_hwVersion);
        CSWFileReader reader;
        int size;
        bool exists = reader.exists(s_hwVersionPath, 0);
        if (!exists || (size = reader.size(s_hwVersionPath)) == 1) {
            CSWFileWriter writer;
            writer.create(s_hwVersionPath);
            if (!writer.open(s_hwVersionPath, 1)) {
                trace.error(s_openFailed, s_hwVersionPath.c_str());
                return false;
            }
            if (!writer.write((int)m_hwVersion)) {
                trace.error(s_saveFailed, m_hwVersion, s_hwVersionPath.c_str());
                return false;
            }
            trace.info(s_saved, m_hwVersion, s_hwVersionPath.c_str());
            return true;
        }
        trace.info(s_notSaved, exists, size);
        return false;
    }
    trace.warning(s_zeroNotSaved, 0, m_swVersion);
    return false;
}

void CSWDLITClient::onDownloadStateUpdate(const int &state, const int &result)
{
    if (result == 2 && state == 2) {
        saveHwVersion();
        if (!m_hwVersion)
            m_isSavePending = 1;
    }
}

void CSWDLITClient::onTimer(const CSWTimer *timer)
{
    CHBTrace trace(&s_traceOnTimer);
    if (m_timer.matches(timer)) {
        setUserInfo(1, CHBString(s_noText));
        m_isDelayed = 1;
        m_timer.start(10000, 1);
        setKeepAlive();
    } else if (m_versionTimer.matches(timer)) {
        requestVersionList();
    } else {
        CASWDLClient::onTimer(timer);
    }
}

void CSWDLITClient::responseStartUpdate(unsigned blockSize, const int &result)
{
    CHBTrace trace(&s_traceResponseStartUpdate);
    trace.info(s_startUpdate, s_prefix, m_downloading, m_state, result);
    if (result == 0) {
        m_state = 2;
        CSGTelephonyDeviceSWUpdateClientBase::request(0xc0000000, true);
        m_transferSize = blockSize;
        if (m_block) {
            delete m_block;
            m_block = 0;
        }
        m_block = new CASWDLByteList(m_transferSize);
        m_requestedPosition = 0;
        m_dataPosition = 0;
        m_cachePosition = 0;
        if (m_downloading) {
            if (!m_isOpening)
                getBlock(0);
            else
                trace.info(s_waitForOpen, s_prefix);
        }
    } else {
        trace.error(s_startUpdateFailed, result);
        abortUpdate(errorOf(result) - 126);
    }
}

void CSWDLITClient::transferData()
{
    CHBTrace trace(&s_traceTransferData);
    if (m_cachePosition >= m_transferSize)
        hbAssertFailed(320, s_file);
    if (!m_block)
        hbAssertFailed(321, s_file);
    if (!m_connected) {
        trace.info(s_cancelTransfer, s_prefix);
        return;
    }
    trace.info(s_dataSize, s_prefix, m_dataSize);
    trace.info(s_dataPosition, s_prefix, m_dataPosition);
    trace.info(s_blockSize, s_prefix, m_transferSize);
    trace.info(s_cachePosition, s_prefix, m_cachePosition);
    if (m_cachePosition == 0)
        m_block->fill(0, 0);
    if (m_dataSize - m_dataPosition >= m_transferSize && m_dataPosition < m_dataSize) {
        CSWString bytes;
        bytes.setWidth(0).setHex(1);
        unsigned count = m_transferSize - m_cachePosition;
        if (count > 20)
            count = 20;
        for (int i = 0; i < (int)count; i++)
            bytes << CSWString(s_space) << (int)m_data[m_dataPosition + i];
        trace.info(s_fromCache, s_prefix, bytes.c_str());
        m_block->write(m_cachePosition, m_transferSize - m_cachePosition, m_data + m_dataPosition);
        trace.info(s_callTransferData, s_prefix);
        requestTransferData(*m_block);
        m_isTransferring = 1;
        m_timer.start(10000, 1);
        m_dataPosition += m_transferSize;
        m_cachePosition = 0;
    } else if (m_transferred + m_dataSize - m_dataPosition < (unsigned)m_fileSize) {
        CSWString bytes;
        bytes.setWidth(0).setHex(1);
        unsigned count = m_dataSize - m_dataPosition - m_cachePosition;
        if (count > 20)
            count = 20;
        for (int i = 0; i < (int)count; i++)
            bytes << CSWString(s_space) << (int)m_data[m_dataPosition + i];
        trace.info(s_useLastBytes, s_prefix, bytes.c_str());
        m_block->write(m_cachePosition, m_dataSize - m_dataPosition - m_cachePosition, m_data + m_dataPosition);
        m_dataPosition = m_cachePosition = m_dataSize - m_dataPosition;
        getBlock(m_requestedPosition = m_transferred);
    } else if (m_dataPosition < m_dataSize) {
        CSWString bytes;
        bytes.setWidth(0).setHex(1);
        unsigned count = m_dataSize - m_dataPosition - m_cachePosition;
        if (count > 20)
            count = 20;
        for (int i = 0; i < (int)count; i++)
            bytes << CSWString(s_space) << (int)m_data[m_dataPosition + i];
        trace.info(s_transferLastBytes, s_prefix, bytes.c_str());
        m_block->write(m_cachePosition, m_dataSize - m_dataPosition - m_cachePosition, m_data + m_dataPosition);
        m_dataPosition += m_dataSize - m_dataPosition;
        if (m_dataPosition != m_dataSize)
            hbAssertFailed(393, s_file);
        trace.info(s_callTransferData, s_prefix);
        requestTransferData(*m_block);
        m_isTransferring = 1;
        m_timer.start(10000, 1);
    } else {
        trace.info(s_finished, s_prefix);
        m_state = 4;
        closeFile();
    }
}

void CSWDLITClient::responseTransferData(const int &result)
{
    CHBTrace trace(&s_traceResponseTransferData);
    m_timer.stop();
    m_isTransferring = 0;
    if (result == 0) {
        m_transferred += m_transferSize;
        trace.info(s_transferOk, m_transferred, m_downloading);
        if (m_downloading) {
            if (m_isDelayed)
                setUserInfo(2, CHBString(s_noText));
            else
                setUserInfo(0, CHBString(s_noText));
            transferData();
        }
    } else {
        trace.error(s_transferFailed, result);
        abortUpdate(errorOf(result) - 110);
    }
}

void CSWDLITClient::updateModuleInfo()
{
    CSWStringList names;
    names.append(CHBString(s_nad));
    CASWDLByteList types;
    types.append(m_hwVersion);
    CASWDLVersionList versions;
    versions.append(0);
    CASWDLVersionList sizes;
    sizes.append(m_swVersion);
    setModuleInfo(names, types, versions, sizes);
    sendDeviceDescription(0);
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    if (!container)
        hbAssertFailed(831, s_file);
    container->setNadPending();
}

void CSWDLITClient::responseVersionList(const CSWVersionInfoList &versions)
{
    CHBTrace trace(&s_traceResponseVersionList);
    m_timer.stop();
    for (int i = 0; i < versions.count(); i++) {
        const CSWVersionInfo &info = versions.at(i);
        trace.info(s_versionInfo, i, info.m_type, versions.at(i).m_name.c_str(), versions.at(i).m_version.c_str());
        if (versions.at(i).type() == SoftwareVersion && versions.at(i).m_name == CHBString(s_nadPhoneSw)) {
            trace.info(s_nadSwVersion, versions.at(i).m_version.c_str());
            unsigned major = 0;
            if (scanText(versions.at(i).m_version.c_str(), s_majorMinor, &major, &m_swVersion) == 2)
                m_swVersion += major * 1000;
        } else if (versions.at(i).type() == HardwareVersion && versions.at(i).m_name == CHBString(s_nadPhoneHw)) {
            trace.info(s_nadHwVersion, versions.at(i).m_version.c_str());
            scanText(versions.at(i).m_version.c_str(), s_number, &m_hwVersion);
        }
    }
    if (m_hwVersion == 1 && m_swVersion == 1)
        m_hwVersion = 0;
    if (m_isSavePending && m_hwVersion) {
        m_isSavePending = 0;
        saveHwVersion();
    }
    if (!m_hwVersion) {
        CSWFileReader reader;
        if (!reader.open(s_hwVersionPath, 1, true))
            trace.error(s_openPersistenceFailed, s_hwVersionPath.c_str());
        else if (!reader.read((int &)m_hwVersion))
            trace.error(s_readPersistenceFailed, s_hwVersionPath.c_str());
        if (m_hwVersion) {
            trace.warning(s_hwVersionNow, m_hwVersion);
            swdlContainer()->setNadHwVersion(m_hwVersion);
        } else {
            trace.error(s_hwVersionStillZero);
        }
    }
    trace.info(s_settingVersions, m_swVersion, m_hwVersion);
    updateModuleInfo();
    if (!m_hasVersions) {
        m_versionTimer.stop();
        m_hasVersions = 1;
    } else {
        m_proxy->reportState(CSWString(m_name), 0);
        CASWDLClient::onStartApplication();
    }
}
