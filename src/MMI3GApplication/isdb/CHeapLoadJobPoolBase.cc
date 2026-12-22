/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZN20CHeapLoadJobPoolBaseC2EiiP15CHeapJobCreator=0x08cc49b4 _ZN20CHeapLoadJobPoolBaseD2Ev=0x08cc49f8 _ZN20CHeapLoadJobPoolBaseD1Ev=0x08cc4a60 _ZN20CHeapLoadJobPoolBaseD0Ev=0x08cc4ac8 _ZTV20CHeapLoadJobPoolBase=0x09827108 _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 */
#include "CHeapLoadJobPoolBase.h"
#include "CGnTrace.h"
#include "CHeapLock.h"

extern const char s_jobPool[] __asm__("s_09827118");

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

