/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN12CASWDLClientC2ERK9CHBStringhi19CASWDLClientOptions=0x086b2828 _ZN12CASWDLClientD2Ev=0x086b26f4 _ZN14CASWDLByteListC1Ev=0x08085636 _ZN14CASWDLByteListD1Ev=0x0808588c _ZN17CASWDLVersionListC1Ev=0x08073e7c _ZN17CASWDLVersionListD1Ev=0x0804d504 _ZN22CSwdlJobFinishedClientC2Ev=0x086aa568 _ZN22CSwdlJobProgressClientC2Ev=0x086aa58c _ZN22CSwdlJobFinishedClientD2Ev=0x086aa278 _ZN22CSwdlJobProgressClientD2Ev=0x086aa298 _ZN12CSwdlJobDataC1ERK9CHBStringS2_S2_S2_iS2_=0x08f9d02c _ZN11CSwdlGpsJobC1EP12CSwdlJobData=0x08fa1430 _ZN14CSwdlGpsClientC1Ej=0x086aadcc _ZN14CSwdlGpsClientD0Ev=0x086aa32c _ZN14CSwdlGpsClientD1Ev=0x086aa488 _ZTV14CSwdlGpsClient=0x095c1f5c _ZN12CASWDLClientC2ERK9CHBStringhiii=0x086b2828 */
#include "CSwdlGpsClient.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"

CSWString currentDirectory() __asm__("FUN_086ec264");
int printLine(const char *format, ...) __asm__("FUN_08048fc4");
int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int startJobThread(const int &priority, CSwdlGpsJob *const &job, const char *name) __asm__("FUN_086aa648");

extern const CSWString s_clientName __asm__("d_09ce4c08");
extern const CHBString s_threadName __asm__("d_09ce4c14");
extern const CHBTraceInfo s_traceOnSystemFileOpened __asm__("d_09ce4c3c");
extern const CHBTraceInfo s_traceOnBlockExReceived __asm__("d_09ce4c30");
extern const CHBTraceInfo s_traceTriggerUpdate __asm__("d_09ce4c18");
extern const CHBTraceInfo s_traceJobFinished __asm__("d_09ce4c48");
extern const CHBTraceInfo s_traceRequestDownload __asm__("d_09ce4c24");
extern const char s_none[] __asm__("d_095c2218");
extern const char s_openedFile[] __asm__("s_095c21f4");
extern const char s_gotBlock[] __asm__("s_095c221c");
extern const char s_written[] __asm__("s_095c223c");
extern const char s_closeFailed[] __asm__("s_095c2254");
extern const char s_closing[] __asm__("s_095c2270");
extern const char s_file[] __asm__("s_095c21c4");
extern const char s_threadNameDefault[] __asm__("s_095c2284");
extern const char s_updating[] __asm__("s_095c2298");
extern const char s_updatingLine[] __asm__("s_095c22a8");
extern const char s_gps[] __asm__("s_095c22e4");
extern const char s_done[] __asm__("s_095c22e8");
extern const char s_doneLine[] __asm__("s_095c22fc");
extern const char s_finishThread[] __asm__("s_095c232c");
extern const char s_finishedWithError[] __asm__("s_095c237c");
extern const char s_finishedWithErrorLine[] __asm__("s_095c23a0");
extern const char s_jobFinished[] __asm__("s_095c23e8");
extern const char s_jobFinishedLine[] __asm__("s_095c23fc");
extern const char s_state[] __asm__("s_095c2434");
extern const char s_noBinary[] __asm__("s_095c2458");
extern const char s_number[] __asm__("s_095c2468");
extern const char s_main[] __asm__("s_095c246c");

CSwdlGpsClient::CSwdlGpsClient(unsigned version)
    : CASWDLClient(CHBString(s_clientName.c_str()), 0, 0, 0, 512),
      m_step(0),
      m_received(0)
{
    m_job = 0;
    m_jobData = 0;
    m_thread.m_id = CSWThreadId::None;
    m_version = version;
    m_jobPending = 0;
    m_reboot = 0;
    registerJobFinished();
    updateModuleInfo();
    sendDeviceDescription(0);
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    container->setGpsPresent(true);
    container->updateGpsState();
}

CSwdlGpsClient::~CSwdlGpsClient()
{
    if (m_job) {
        delete m_job;
        m_job = 0;
    }
    if (m_jobData) {
        delete m_jobData;
        m_jobData = 0;
    }
}

void CSwdlGpsClient::onSystemFileOpened(unsigned char handle, int size)
{
    CHBTrace trace(&s_traceOnSystemFileOpened);
    trace.info(s_openedFile, size, handle);
    CASWDLClient::onSystemFileOpened(handle, size);
    CSWString path(binaryPath().c_str());
    if (!m_writer.open(path, 1)) {
        setErrorInfo(129);
    } else {
        m_received = 0;
        getBlock(0);
        setUserInfo(0, CHBString(s_none));
    }
}

void CSwdlGpsClient::onBlockExReceived(const void *data, int size, int position)
{
    CHBTrace trace(&s_traceOnBlockExReceived);
    trace.info(s_gotBlock, size, position);
    if (!m_writer.write(data, size)) {
        setErrorInfo(130);
        m_writer.close();
    } else {
        m_received += size;
        trace.info(s_written, m_received, m_fileSize);
        if (static_cast<unsigned>(m_received) < static_cast<unsigned>(m_fileSize)) {
            getBlock(m_received);
        } else if (!m_writer.close()) {
            trace.error(s_closeFailed);
            setErrorInfo(131);
        } else {
            trace.info(s_closing);
            closeFile();
        }
    }
}

void CSwdlGpsClient::startJob()
{
    if (!m_job)
        hbAssertFailed(302, s_file);
    m_jobPending = 1;
    if (m_job->isThreaded()) {
        const CHBString &threadName = s_threadName;
        m_thread = startJobThread(1, m_job, threadName.isEmpty() ? s_threadNameDefault : threadName.c_str());
    } else {
        m_job->execute();
    }
}

void CSwdlGpsClient::triggerUpdate()
{
    CHBTrace trace(&s_traceTriggerUpdate);
    if (m_job) {
        delete m_job;
        m_job = 0;
    }
    if (m_jobData) {
        delete m_jobData;
        m_jobData = 0;
    }
    if (m_step == 0) {
        trace.info(s_updating);
        printLine(s_updatingLine);
        m_step = 1;
        m_jobData = new CSwdlJobData(currentDirectory().str(), binaryPath(), CHBString(s_none), CHBString(s_none), 0,
                                     CHBString(s_gps));
        m_job = new CSwdlGpsJob(m_jobData);
        startJob();
    } else if (m_step == 1) {
        trace.info(s_done, m_downloading);
        printLine(s_doneLine);
        m_step = 0;
        m_writer.remove(CSWString(binaryPath()));
        if (m_downloading)
            CASWDLClient::setDownloadFinished();
        else
            m_reboot = 1;
    }
}

void CSwdlGpsClient::onJobFinished(const CSwdlJobEvent *event)
{
    CHBTrace trace(&s_traceJobFinished);
    if (event->m_job != m_job || m_aborting)
        return;
    m_jobPending = 0;
    if (event->m_job->isThreaded()) {
        trace.info(s_finishThread);
        joinThread(m_thread.m_id);
        m_thread.m_id = CSWThreadId::None;
    }
    unregisterJobProgress(this);
    if (m_job->m_error) {
        if (trace.isEnabled(64))
            trace.debug(s_finishedWithError, m_job->m_error);
        printLine(s_finishedWithErrorLine, m_job->m_error);
        if (m_job) {
            delete m_job;
            m_job = 0;
        }
        if (m_jobData) {
            delete m_jobData;
            m_jobData = 0;
        }
        setErrorInfo(132);
    } else {
        if (m_job) {
            delete m_job;
            m_job = 0;
        }
        if (m_jobData) {
            delete m_jobData;
            m_jobData = 0;
        }
        trace.info(s_jobFinished);
        printLine(s_jobFinishedLine);
        triggerUpdate();
    }
}

void CSwdlGpsClient::requestDownload()
{
    CHBTrace trace(&s_traceRequestDownload);
    trace.info(s_state, m_active, m_reboot, m_pendingError, m_jobPending);
    if (!m_active) {
        openSystemFile(0, true);
    } else {
        m_active = 0;
        CSWFileReader reader;
        int missing = reader.directoryExists(CSWString(binaryPath()), 0) ^ 1;
        if (missing) {
            trace.info(s_noBinary);
            openSystemFile(0, true);
        } else if (m_reboot) {
            m_reboot = 0;
            CASWDLClient::setDownloadFinished();
        } else if (m_pendingError) {
            setErrorInfo(m_pendingError);
        } else if (!m_jobPending) {
            triggerUpdate();
            registerJobProgress(this);
        }
    }
}

void CSwdlGpsClient::updateModuleInfo()
{
    CSWNotifier *notifier = swdlContainer()->notifier();
    unsigned number = 0;
    scanText(notifier->train().c_str(), s_number, &number);
    CSWStringList names;
    names.append(CHBString(s_main));
    CASWDLByteList types;
    types.append(number);
    CASWDLVersionList versions;
    versions.append(0);
    CASWDLVersionList sizes;
    sizes.append(m_version);
    setModuleInfo(names, types, versions, sizes);
}
