/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _Znwj=0x0807e738 _ZdaPv=0x0807e3c4 _ZdlPv=0x0807e414 _ZN21CPersistencyFileIOJobC1Ev=0x08523200 _ZN21CPersistencyFileIOJobD1Ev=0x0851a6c0 _ZN21CPersistencyFileIOJobC1ERKS_=0x0851add0 _ZN7CHBListI21CPersistencyFileIOJobE6appendERKS0_=0x0851ecd4 _ZN7CHBListI21CPersistencyFileIOJobE5firstEv=0x0851b6b8 _ZN7CHBListI21CPersistencyFileIOJobE11removeFirstEv=0x08519348 _ZN7CHBListI21CPersistencyFileIOJobEixEi=0x0851b67c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN22CPersistencyFileIOBaseC2ER25CPersistencySysCtrlConfig=0x08522f30 _ZN22CPersistencyFileIOBaseD2Ev=0x08523034 _ZN18CPersistencyThreadC2Ev=0x08c781e8 _ZTV22CPersistencyFileIOBase=0x0954e4c4 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZTV18CPersistencyFileIO=0x0954b6f0 _ZN7CHBListI21CPersistencyFileIOJobEC1Ev=0x0851a9c4 _ZN7CHBListI21CPersistencyFileIOJobED1Ev=0x0851b09c _ZN17CPersistencyMutexC1Eii=0x080847d8 _ZN17CPersistencyMutexD1Ev=0x080847ec _ZN21CPersistencyFileCacheC1Ev=0x0851c698 _ZN21CPersistencyFileCacheD1Ev=0x0851d4d8 _ZN23CPersistencyInterfaceIdC1ERKS_=0x08084d7e _ZN23CPersistencyInterfaceIdD1Ev=0x08084da2 _Znaj=0x0807e3b0 _ZN18CPersistencyFileIOD1Ev=0x0851d6a4 _ZN18CPersistencyFileIOD0Ev=0x0851d528 _ZN18CPersistencyFileIOC1EPPS_R25CPersistencySysCtrlConfig=0x0851e198 _ZN28CPersistencyTransactionEventC1EiRK20CPersistencyResponse=0x085164c8 _ZN28CPersistencyTransactionEventD1Ev=0x085164e4 */
#include "CPersistencyRegistration.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern const CPersistencyInterfaceId sInterfaceId __asm__("d_09cdf5d0");
extern CPersistencyFileIOObserver *sDefaultObserver __asm__("d_09a3798c");
extern int sStarted __asm__("d_09a379b4");
extern const char sSlash[] __asm__("s_0954be28");
extern const char sDtor[] __asm__("s_0954c8c0");
extern const char sSetFullyOperable[] __asm__("s_0954c964");
extern const char sNotAvailable[] __asm__("s_0954c978");
extern const char sNotAvailableEarly[] __asm__("s_0954c9b8");
extern const char sNotAvailableNormal[] __asm__("s_0954c9f0");
extern const char sReadOnly[] __asm__("s_0954ca2c");
extern const char sReadOnlyEarly[] __asm__("s_0954ca68");
extern const char sReadOnlyNormal[] __asm__("s_0954ca9c");
extern const char sReadOnlyNotOperable[] __asm__("s_0954cad0");
extern const char sFullyNotOperable[] __asm__("s_0954cb10");
extern const char sPersistenceNotAvailable[] __asm__("s_0954cb54");
extern const char sJournal[] __asm__("s_0954cb88");
extern const char sCtor[] __asm__("s_0954cb90");
extern const char sDataPath[] __asm__("s_0954cb98");
extern const char sInitialized[] __asm__("s_0954cba8");
extern const char sExecute[] __asm__("s_0954d02c");
extern const char sExecuteReadOnly[] __asm__("s_0954d038");
extern const char sAccessingQueue[] __asm__("s_0954d05c");
extern const char sQueueSize[] __asm__("s_0954d080");

void *operator new(unsigned) throw();
char *getcwd(char *path, unsigned size) __asm__("FUN_0804bdec");

CPersistencyFileIOBase::CPersistencyFileIOBase(CPersistencySysCtrlConfig &config)
    : m_dataPath(config.fileLocation()), m_earlyPath(config.earlyFileLocation()),
      m_normalPath(config.normalFileLocation()), m_observer(0), m_numberOfProfiles(config.numberOfProfiles()),
      m_normalLimit(config.normalLimit()), m_earlyLimit(config.earlyLimit()),
      m_newFileLimit(config.newFileLimit()), m_fillPercentage(config.fillPercentage()),
      m_maxJobs(config.maxJobs()), m_journalPath(config.exportLocation())
{
    unsigned minimum = (unsigned)(m_fillPercentage * m_normalLimit) / 5000;
    if (minimum < (unsigned)m_newFileLimit)
        m_newFileLimit = minimum;
    if (!m_newFileLimit)
        m_newFileLimit = 1;
}

CPersistencyFileIO::CPersistencyFileIO(CPersistencyFileIO **instance, CPersistencySysCtrlConfig &config)
    : CPersistencyFileIOBase(config), m_exportHandler(0), m_mutex(1, 0), m_threadId(32767), m_retryDelay(100),
      m_cleanupTimer(0), m_journalName(sJournal), m_knownFiles(config.knownFiles()),
      m_reservedSize(config.fillPercentage() * 8 / 10), m_interfaceId(sInterfaceId)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sCtor);
    m_readBuffer.m_data = new char[1024];
    m_readBuffer.m_size = m_readBuffer.m_data ? 1024 : 0;
    m_buffer.m_data = new char[1024];
    m_buffer.m_size = m_buffer.m_data ? 1024 : 0;
    char directory[1024];
    getcwd(directory, sizeof(directory));
    if (config.fileLocation().left(1) != CHBString(sSlash)) {
        m_dataPath = directory;
        m_dataPath.append(sSlash);
        m_dataPath.append(config.fileLocation());
    } else {
        m_dataPath = config.fileLocation();
    }
    while (m_dataPath.mid(1) == CHBString(sSlash))
        m_dataPath.truncate(m_dataPath.length() - 1);
    trace.info(sDataPath, m_dataPath.c_str());
    CPersistencyState *state = CPersistencyState::instance();
    if (waitForPath(m_earlyPath.c_str(), 4)) {
        scanDirectory(m_earlyFiles, 1);
        if (waitForPath(m_normalPath.c_str(), 4)) {
            scanDirectory(m_normalFiles, 0);
            state->setState(CPersistencyState::READ_ONLY);
            trace.info(sInitialized);
        }
    }
    if (instance)
        *instance = this;
}

CPersistencyFileIO::~CPersistencyFileIO()
{
    CHBTrace trace(&tiFileIO);
    trace.info(sDtor);
    while (m_jobs.count() > 0) {
        CPersistencyFileIOJob &job = m_jobs.first();
        if (job.m_data)
            delete[] job.m_data;
        if (job.m_fileName)
            delete job.m_fileName;
        m_jobs.removeFirst();
    }
    if (sDefaultObserver) {
        operator delete(sDefaultObserver);
        sDefaultObserver = 0;
    }
    if (m_readBuffer.m_data) {
        delete[] m_readBuffer.m_data;
        m_readBuffer.m_data = 0;
    }
    if (m_buffer.m_data) {
        delete[] m_buffer.m_data;
        m_buffer.m_data = 0;
    }
}
