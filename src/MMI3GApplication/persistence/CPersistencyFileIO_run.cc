/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBByteStreamC1Ev=0x0807dd08 _ZN13CHBByteStreamD1Ev=0x0807d524 _Znwj=0x0807e738 _ZdaPv=0x0807e3c4 _ZdlPv=0x0807e414 _ZN21CPersistencyFileIOJobC1Ev=0x08523200 _ZN21CPersistencyFileIOJobD1Ev=0x0851a6c0 _ZN21CPersistencyFileIOJobC1ERKS_=0x0851add0 _ZN7CHBListI21CPersistencyFileIOJobE6appendERKS0_=0x0851ecd4 _ZN7CHBListI21CPersistencyFileIOJobE5firstEv=0x0851b6b8 _ZN7CHBListI21CPersistencyFileIOJobE11removeFirstEv=0x08519348 _ZN7CHBListI21CPersistencyFileIOJobEixEi=0x0851b67c _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 sprintf=0x0804bf58 _ZN7CHBListI21CPersistencyFileIOJobE6removeEii=0x0851d2ac _ZN28CPersistencyTransactionEventC1EiRK20CPersistencyResponse=0x085164c8 */
#include "CPersistencyFileIO.h"

extern const CHBTraceInfo tiFileIO __asm__("d_09cdf570");
extern int sStarted __asm__("d_09a379b4");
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
extern const char sExecute[] __asm__("s_0954d02c");
extern const char sExecuteReadOnly[] __asm__("s_0954d038");
extern const char sAccessingQueue[] __asm__("s_0954d05c");
extern const char sQueueSize[] __asm__("s_0954d080");

void *operator new(unsigned) throw();
void hbSleep(int ms) __asm__("FUN_08080784");

static inline CHBTimer *createTimer(CPersistencyFileIO *fileIO)
{
    CHBTimerListener *listener = fileIO;
    return new CHBTimer(listener);
}

inline void CPersistencyFileIO::startCleanupTimer()
{
    if (!m_cleanupTimer) {
        m_cleanupTimer = createTimer(this);
    } else {
        m_cleanupTimer->stop();
    }
    m_cleanupTimer->start(30000, 1);
}

int CPersistencyFileIO::setFullyOperable(const int &operable)
{
    CHBTrace trace(&tiFileIO);
    trace.info(sSetFullyOperable);
    int result = 0;
    CPersistencyState *state = CPersistencyState::instance();
    switch (state->state()) {
    case CPersistencyState::NOT_AVAILABLE:
        if (operable == 1) {
            trace.info(sNotAvailable);
            if (waitForPath(m_earlyPath.c_str(), 2)) {
                scanDirectory(m_earlyFiles, 1);
                trace.info(sNotAvailableEarly);
                if (waitForPath(m_normalPath.c_str(), 2)) {
                    scanDirectory(m_normalFiles, 0);
                    trace.info(sNotAvailableNormal);
                    state->setState(CPersistencyState::FULLY_OPERABLE);
                    startCleanupTimer();
                    result = 1;
                }
            }
        } else {
            result = 1;
        }
        break;
    case CPersistencyState::READ_ONLY:
        if (operable == 1) {
            trace.info(sReadOnly);
            if (waitForPath(m_earlyPath.c_str(), 2)) {
                trace.info(sReadOnlyEarly);
                if (waitForPath(m_normalPath.c_str(), 2)) {
                    trace.info(sReadOnlyNormal);
                    state->setState(CPersistencyState::FULLY_OPERABLE);
                    startCleanupTimer();
                    result = 1;
                }
            }
        } else {
            trace.info(sReadOnlyNotOperable);
            state->setState(CPersistencyState::SHUTDOWN);
            result = 1;
        }
        break;
    case CPersistencyState::FULLY_OPERABLE:
        if (operable == 0) {
            trace.info(sFullyNotOperable);
            state->setState(CPersistencyState::SHUTDOWN);
        }
        result = 1;
        break;
    case CPersistencyState::SHUTDOWN:
        if (operable == 1) {
            if (waitForPath(m_earlyPath.c_str(), 2) && waitForPath(m_normalPath.c_str(), 2)) {
                state->setState(CPersistencyState::FULLY_OPERABLE);
                startCleanupTimer();
                result = 1;
            }
        } else {
            result = 1;
        }
        break;
    default:
        trace.info(sPersistenceNotAvailable);
        break;
    }
    return result;
}

int CPersistencyFileIO::run()
{
    CHBTrace trace(&tiFileIO);
    trace.info(sExecute);
    CPersistencyState *state = CPersistencyState::instance();
    int delay = 2000;
    if (state->state() == CPersistencyState::READ_ONLY || state->state() == CPersistencyState::NOT_AVAILABLE) {
        trace.info(sExecuteReadOnly);
        return 2000;
    }
    trace.info(sAccessingQueue);
    m_mutex.lock();
    if (m_jobs.count() > 0) {
        CPersistencyFileIOJob job(m_jobs[0]);
        trace.info(sQueueSize, m_jobs.count(), job.m_type);
        if (!sStarted) {
            sStarted = 1;
            hbSleep(1);
        }
        switch (job.m_type) {
        case 1:
            processTransactionStoreData(job);
            processTransactionResponse(job);
            break;
        case 2:
            processTransactionExport(job);
            processTransactionResponse(job);
            break;
        case 3:
            waitForMedium(job);
            break;
        case 4:
            cleanUp(job);
            break;
        case 5:
            writeJournal(job);
            break;
        case 6:
            processTransactionResponse(job);
            break;
        case 8:
            processDeleteFiles(job);
            processTransactionResponse(job);
            break;
        case 9:
            removeTemporaryFiles();
            break;
        }
        if (job.m_data)
            delete[] job.m_data;
        if (job.m_fileName)
            delete job.m_fileName;
        m_jobs.remove(0, 0);
        if (m_jobs.count() > 0)
            delay = 0;
        m_mutex.unlock();
    } else {
        m_mutex.unlock();
    }
    return delay;
}
