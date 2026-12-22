/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 _ZN8CHeapJobC2Ev=0x08ca7748 _ZN18CHeapSingleFileJobC1Ev=0x08cc42b0 _ZTV18CHeapSingleFileJob=0x09826e28 */
#include "CHeapSingleFileJob.h"
#include "CGnTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);

extern const CGnTraceContext traceHandleJobFail __asm__("d_098270d8");
extern const CGnTraceContext traceRunJob __asm__("d_098270e4");
extern const CGnTraceContext traceHandleJob __asm__("d_098270f0");
extern const char s_errorCodeERROK[] __asm__("s_09826f64");
extern const char s_jobFailedErrorCode[] __asm__("s_09826f78");
extern const char s_mJobQueue[] __asm__("s_09826fb0");
extern const char s_jobQueueDoesNotExist[] __asm__("s_09826f94");
extern const char s_mIsStarted[] __asm__("s_09826fe4");
extern const char s_jobIsNotStarted[] __asm__("s_09826ff4");
extern const char s_mLoader[] __asm__("s_09827028");
extern const char s_loaderObjectDoesNotExist[] __asm__("s_09827008");

static inline int isNull(const void *pointer) { return pointer == 0; }

CHeapSingleFileJob::CHeapSingleFileJob() : m_data(0), m_offset(0), m_dataSize(0), m_position(0), m_232(0)
{
}

void CHeapSingleFileJob::fail(int error)
{
    CGnTraceScope trace(&traceHandleJobFail);
    if (!(error != ErrorNone))
        GN_ASSERT(&traceHandleJobFail, GnError, 132, s_errorCodeERROK, (s_jobFailedErrorCode, error));
    if (m_data)
        memset(m_data, 0, m_dataSize);
    if (!m_jobQueue)
        GN_ASSERT(&traceHandleJobFail, GnError, 137, s_mJobQueue, (s_jobQueueDoesNotExist));
    if (m_jobQueue)
        m_jobQueue->finishJob(m_jobId, error);
}

void CHeapSingleFileJob::start()
{
    CGnTraceScope trace(&traceRunJob);
    if (m_10[0])
        GN_ASSERT(&traceRunJob, GnError, 110, s_mIsStarted, (s_jobIsNotStarted));
    m_10[0] = 1;
    if (!m_loader)
        GN_ASSERT(&traceRunJob, GnError, 113, s_mLoader, (s_loaderObjectDoesNotExist));
    if (!m_loader || !m_loader->startJob(this))
        fail(ErrorRead);
}

void CHeapSingleFileJob::handleData(const void *data, unsigned long long offset, unsigned size)
{
    CGnTraceScope trace(&traceHandleJob);
    CGnTraceNull nullTraceData;
    CGnTraceNull nullTraceOffset;
    CGnTraceNull nullTraceSize;
    CGnTraceNull nullTracePosition;
    CGnTraceNull nullTraceError;
    int isFinished = 1;
    if (isNull(m_data) | isNull(data)) {
        m_error = 0;
    } else {
        if (offset <= m_offset + m_position && offset + size > m_offset + m_position &&
            offset + size <= m_offset + m_dataSize) {
            if (offset != m_offset + m_position)
                m_position = offset - m_offset;
            memcpy(m_data + m_position, data, size);
            m_position += size;
            if (m_position == m_dataSize)
                m_error = 1;
            else
                isFinished = 0;
        } else {
            if (offset > m_offset + m_position || size + m_position > m_dataSize)
                m_error = 0;
            isFinished = 0;
        }
    }
    if (isFinished)
        m_jobQueue->finishJob(m_jobId, m_error ? ErrorNone : ErrorRead);
}
