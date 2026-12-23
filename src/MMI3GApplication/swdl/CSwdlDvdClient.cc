/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN13CSWFileWriterC1Ev=0x086e4808 _ZN13CSWFileWriterD1Ev=0x086e5bfc _ZN13CSWStringListC1Ev=0x080642b0 _ZN13CSWStringListD1Ev=0x0804d4b0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN12CASWDLClientC2ERK9CHBStringhiii=0x086b2828 _ZN12CASWDLClientD2Ev=0x086b26f4 _ZN14CASWDLByteListC1Ev=0x08085636 _ZN14CASWDLByteListD1Ev=0x0808588c _ZN17CASWDLVersionListC1Ev=0x08073e7c _ZN17CASWDLVersionListD1Ev=0x0804d504 _ZN22CSwdlJobFinishedClientC2Ev=0x086aa568 _ZN22CSwdlJobProgressClientC2Ev=0x086aa58c _ZN22CSwdlJobFinishedClientD2Ev=0x086aa278 _ZN22CSwdlJobProgressClientD2Ev=0x086aa298 _ZN12CSwdlJobDataC1ERK9CHBStringS2_S2_S2_iS2_=0x08f9d02c _ZN11CSwdlDvdJobC1EP12CSwdlJobData=0x08fa03b0 _ZN14CSwdlDvdClientC1Ev=0x086b0258 _ZN14CSwdlDvdClientD0Ev=0x086b000c _ZN14CSwdlDvdClientD1Ev=0x086b0170 _ZTV14CSwdlDvdClient=0x095c40a4 */
#include "CSwdlDvdClient.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CHBTrace.h"

CSWString currentDirectory() __asm__("FUN_086ec264");
int printLine(const char *format, ...) __asm__("FUN_08048fc4");
extern "C" int system(const char *command) __asm__("FUN_085d08d4");
void sleepMilliseconds(int milliseconds) __asm__("FUN_08080784");
int startJobThread(const int &priority, CSwdlJob *const &job, const char *name) __asm__("FUN_086b03fc");

extern const CSWString s_clientName __asm__("d_09ce4e1c");
extern const CHBString s_threadName __asm__("d_09ce4e28");
extern const CHBTraceInfo s_traceRequestDownload __asm__("d_09ce4e44");
extern const CHBTraceInfo s_traceJobFinished __asm__("d_09ce4e68");
extern const CHBTraceInfo s_traceTriggerUpdate __asm__("d_09ce4e2c");
extern const CHBTraceInfo s_traceStartJob __asm__("d_09ce4e38");
extern const CHBTraceInfo s_traceOnBlockExReceived __asm__("d_09ce4e50");
extern const CHBTraceInfo s_traceCtor __asm__("d_09ce4e74");
extern const char s_none[] __asm__("d_095c4340");
extern const char s_binaryRemoved[] __asm__("s_095c4390");
extern const char s_gotBlock[] __asm__("s_095c4364");
extern const char s_startInThread[] __asm__("s_095c43bc");
extern const char s_threadNameDefault[] __asm__("s_095c43e0");
extern const char s_execute[] __asm__("s_095c43f4");
extern const char s_finishThread[] __asm__("s_095c440c");
extern const char s_updatingLine[] __asm__("s_095c4458");
extern const char s_doneLine[] __asm__("s_095c4494");
extern const char s_finishedWithErrorLine[] __asm__("s_095c44c4");
extern const char s_jobFinishedLine[] __asm__("s_095c4508");
extern const char s_startDriver[] __asm__("s_095c4540");
extern const char s_binaryMissing[] __asm__("s_095c455c");
extern const char s_binaryPresent[] __asm__("s_095c4588");
extern const char s_main[] __asm__("s_095c45b4");

static inline void startListening(CSwdlDvdClient *client)
{
    registerJobProgress(client);
}

static inline void stopListening(CSwdlDvdClient *client)
{
    unregisterJobProgress(client);
}

CSwdlDvdClient::CSwdlDvdClient() : CASWDLClient(CHBString(s_clientName.c_str()), 0, 0, 0, 512), m_step(0)
{
    m_job = 0;
    m_jobData = 0;
    m_thread.m_id = CSWThreadId::None;
    m_swVersion = 0;
    m_hwIndex = 0;
    CHBTrace trace(&s_traceCtor);
    if (swdlContainer()->downloadMode() == 1 && binaryExists()) {
        trace.error(s_binaryRemoved);
        m_writer.removeDirectory(directory());
    }
    sendDeviceDescription(1);
    registerJobFinished();
}

CSwdlDvdClient::~CSwdlDvdClient()
{
    if (m_job) {
        delete m_job;
        m_job = 0;
    }
    if (m_jobData) {
        delete m_jobData;
        m_jobData = 0;
    }
    unregisterJobFinished();
}

void CSwdlDvdClient::onBlockExReceived(const void *data, int size, int position)
{
    CHBTrace trace(&s_traceOnBlockExReceived);
    trace.info(s_gotBlock, size, position);
    int failed = m_writer.open(binaryPath(), 1) ^ 1;
    if (failed)
        setErrorInfo(129);
    else if (!m_writer.write(data, size))
        setErrorInfo(130);
    else if (!m_writer.close())
        setErrorInfo(131);
    else
        closeFile();
}

bool CSwdlDvdClient::binaryExists()
{
    CSWFileReader reader;
    return reader.exists(binaryPath(), 0);
}

void CSwdlDvdClient::startJob(CSwdlDvdJob *job)
{
    CHBTrace trace(&s_traceStartJob);
    if (job->isThreaded()) {
        trace.info(s_startInThread);
        const CHBString &threadName = s_threadName;
        m_thread = startJobThread(1, job, threadName.isEmpty() ? s_threadNameDefault : threadName.c_str());
    } else {
        trace.info(s_execute);
        job->execute();
    }
}

void CSwdlDvdClient::triggerUpdate()
{
    CHBTrace trace(&s_traceTriggerUpdate);
    if (m_job && m_job->isThreaded() && static_cast<unsigned short>(m_thread.m_id) != CSWThreadId::None) {
        trace.info(s_finishThread);
        joinThread(m_thread.m_id);
        m_thread.m_id = CSWThreadId::None;
        m_step = 0;
    }
    if (m_job) {
        delete m_job;
        m_job = 0;
    }
    if (m_jobData) {
        delete m_jobData;
        m_jobData = 0;
    }
    if (m_step == 0) {
        printLine(s_updatingLine);
        m_step = 1;
        m_jobData = new CSwdlJobData(currentDirectory().str(), CHBString(binaryPath().c_str()), CHBString(s_none),
                                     CHBString(s_none), 0, CHBString(s_clientName.c_str()));
        m_job = new CSwdlDvdJob(m_jobData);
        startJob(m_job);
    } else if (m_step == 1) {
        printLine(s_doneLine);
        m_step = 0;
        m_writer.removeDirectory(directory());
        sleepMilliseconds(5000);
        CASWDLClient::setDownloadFinished();
    }
}

void CSwdlDvdClient::onJobFinished(const CSwdlJobEvent *event)
{
    CHBTrace trace(&s_traceJobFinished);
    if (event->m_job != m_job)
        return;
    if (event->m_job->isThreaded()) {
        trace.info(s_finishThread);
        joinThread(m_thread.m_id);
        m_thread.m_id = CSWThreadId::None;
    }
    stopListening(this);
    int error = m_job->m_error;
    if (error) {
        printLine(s_finishedWithErrorLine, error);
        if (m_job) {
            delete m_job;
            m_job = 0;
        }
        if (m_jobData) {
            delete m_jobData;
            m_jobData = 0;
        }
        setErrorInfo(132);
        m_step = 0;
    } else {
        if (m_job) {
            delete m_job;
            m_job = 0;
        }
        if (m_jobData) {
            delete m_jobData;
            m_jobData = 0;
        }
        printLine(s_jobFinishedLine);
        triggerUpdate();
    }
}

void CSwdlDvdClient::requestDownload()
{
    CHBTrace trace(&s_traceRequestDownload);
    system(s_startDriver);
    if (!binaryExists()) {
        trace.info(s_binaryMissing);
        m_writer.makeDirectory(directory());
        openSystemFile(0, true);
    } else {
        trace.info(s_binaryPresent);
        triggerUpdate();
        startListening(this);
    }
}

void CSwdlDvdClient::updateModuleInfo()
{
    CSWStringList names;
    names.append(CHBString(s_main));
    CASWDLByteList types;
    types.append(m_hwIndex);
    CASWDLVersionList versions;
    versions.append(0);
    CASWDLVersionList sizes;
    sizes.append(m_swVersion);
    setModuleInfo(names, types, versions, sizes);
}
