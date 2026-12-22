/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN18CHeapSingleFileJobC1Ev=0x08cc42b0 _Znwj=0x0807e738 _ZN20CHeapLoadJobPoolBaseC1EiiP15CHeapJobCreator=0x08cc49b4 _ZN20CHeapLoadJobPoolBaseC2EiiP15CHeapJobCreator=0x08cc49b4 _ZN22CHeapSingleFileJobPoolC1Eii=0x08cc45bc _ZTV22CHeapSingleFileJobPool=0x09826e50 _ZThn52_N22CHeapSingleFileJobPool9createJobEv=0x08cc4830 */
#include "CHeapSingleFileJobPool.h"
#include "CGnTrace.h"

extern CHeapSingleFileJobPool jobPool __asm__("d_09d0b004");

extern const CGnTraceContext traceReadFromSingleFile __asm__("d_098270fc");
extern const char s_job[] __asm__("s_098270bc");
extern const char s_jobWasNotCreated[] __asm__("s_098270c0");

CHeapSingleFileJobPool::CHeapSingleFileJobPool(int initialSize, int growSize)
    : CHeapLoadJobPoolBase(initialSize, growSize, getPool())
{
}

CHeapJobBase *CHeapSingleFileJobPool::createJob()
{
    return new CHeapSingleFileJob;
}

CHeapJobBase *createLoadJob(CGdbLoader *loader, unsigned long long offset, int size, void *data)
{
    CHeapSingleFileJob *job = jobPool.getJob(loader);
    if (job) {
        job->initialise(0, loader, 0);
        job->m_data = (char *)data;
        job->m_offset = offset;
        job->m_dataSize = size;
    }
    return job;
}

int readFromSingleFile(CGdbLoader *loader, CHeapJobQueue *queue, unsigned long long offset, int size, char *data)
{
    CGnTraceScope trace(&traceReadFromSingleFile);
    CHeapJobBase *job = createLoadJob(loader, offset, size, data);
    if (!job)
        GN_ASSERT(&traceReadFromSingleFile, GnError, 34, s_job, (s_jobWasNotCreated));
    if (!job)
        return 0;
    int jobId = queue->insertJob(job);
    if (!jobId) {
        job->freeJob();
        return 0;
    }
    job->start();
    int result = queue->waitForJob(jobId, 0);
    queue->invalidateJobDataBuffer(jobId);
    return result;
}
