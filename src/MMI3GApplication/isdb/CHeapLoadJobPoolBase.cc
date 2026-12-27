/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN20CHeapLoadJobPoolBaseC2EiiP15CHeapJobCreator=0x08cc49b4 _ZN20CHeapLoadJobPoolBaseD2Ev=0x08cc49f8 _ZN20CHeapLoadJobPoolBaseD1Ev=0x08cc4a60 _ZN20CHeapLoadJobPoolBaseD0Ev=0x08cc4ac8 _ZTV20CHeapLoadJobPoolBase=0x09827108 _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 _Znaj=0x0807e760 */
#include "CHeapLoadJobPoolBase.h"
#include "CGnTrace.h"
#include "CHeapLock.h"

extern const CGnTraceContext traceAllocateJob __asm__("d_0982722c");
extern const char s_jobPool[] __asm__("s_09827118");
extern const char s_null[] __asm__("s_09827208");
extern const char s_jobNotAllocated[] __asm__("s_0982720c");

void initialiseJob(CHeapJobBase *job, unsigned short jobId, int isFree) __asm__("FUN_08ca7724");

static inline int isLess(int first, int second) { return first < second; }

CHeapLoadJobPoolBase::CHeapLoadJobPoolBase(int, int growSize, CHeapJobCreator *creator)
    : m_mutex(s_jobPool), m_creator(creator), m_jobs(0), m_jobAmount(0), m_growSize(growSize), m_currentJob(0)
{
}

CHeapLoadJobPoolBase::~CHeapLoadJobPoolBase()
{
    if (m_jobs) {
        for (int index = 0; index < m_jobAmount; index++) {
            if (m_jobs[index])
                delete m_jobs[index];
        }
        delete[] m_jobs;
    }
}

CHeapJobBase *CHeapLoadJobPoolBase::allocateJob()
{
    CGnTraceScope trace(&traceAllocateJob);
    CHeapLock lock(m_mutex);
    while (true) {
        short index;
        for (index = m_currentJob + 1; index < m_jobAmount; index++) {
            if (m_jobs && m_jobs[index] && m_jobs[index]->m_isFree) {
                initialiseJob(m_jobs[index], 0, 0);
                m_currentJob = index;
                return m_jobs[index];
            }
        }
        for (index = 0; index < m_currentJob; index++) {
            if (m_jobs && m_jobs[index] && m_jobs[index]->m_isFree) {
                initialiseJob(m_jobs[index], 0, 0);
                m_currentJob = index;
                return m_jobs[index];
            }
        }
        if (!(m_growSize > 0 && m_jobAmount <= MaximumJobAmount && reallocate(m_jobAmount + m_growSize)))
            break;
    }
    GN_ASSERT(&traceAllocateJob, GnError, 129, s_null, (s_jobNotAllocated));
    return 0;
}

extern const CGnTraceContext traceReallocate __asm__("d_09827220");
extern const char s_newJobs[] __asm__("s_09827188");
extern const char s_jobPoolAllocationFailed[] __asm__("s_09827190");
extern const char s_newJobWasNotCreated[] __asm__("s_098271ac");
extern const char s_newJobsI[] __asm__("s_098271c8");

int CHeapLoadJobPoolBase::reallocate(int newSize)
{
    CGnTraceScope trace(&traceReallocate);
    CGnTraceNull null;
    short *amount = &m_jobAmount;
    CHeapJobBase **newJobs = new CHeapJobBase *[newSize];
    if (!newJobs)
        GN_ASSERT(&traceReallocate, GnError, 65, s_newJobs, (s_jobPoolAllocationFailed));
    if (!newJobs)
        return 0;
    int index;
    for (index = 0; isLess(index, m_jobAmount) & isLess(index, newSize) && m_jobs; index++)
        newJobs[index] = m_jobs[index];
    for (; index < newSize; index++) {
        newJobs[index] = m_creator->createJob();
        if (!newJobs[index])
            GN_ASSERT(&traceReallocate, GnError, 76, s_newJobsI, (s_newJobWasNotCreated));
        if (!newJobs[index]) {
            delete[] newJobs;
            return 0;
        }
        newJobs[index]->m_isFree = 1;
    }
    delete[] m_jobs;
    *amount = newSize;
    m_jobs = newJobs;
    return 1;
}
