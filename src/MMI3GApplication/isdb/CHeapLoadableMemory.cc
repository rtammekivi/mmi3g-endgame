/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: strcpy=0x08048cd0 _ZN11CHeapMemoryC2Eh=0x092534cc _ZN11CHeapMemoryD2Ev=0x09253514 _ZTV19CHeapLoadableMemory=0x099f5718 _ZN19CHeapLoadableMemoryC1EP10CGdbLoaderP15CHeapManagement=0x09253648 _ZN19CHeapLoadableMemoryD1Ev=0x0925367c _ZN19CHeapLoadableMemoryD0Ev=0x09253698 */
#include "CGnTrace.h"
#include "CHeapJobBase.h"
#include "CHeapMemory.h"

extern "C" char *strcpy(char *target, const char *source);

extern const CGnTraceContext traceCreate __asm__("d_099f59e0");
extern const CGnTraceContext traceLoad __asm__("d_099f59ec");
extern const char s_heapLoadableMemory[] __asm__("s_099f59cc");
extern const char s_isCreated[] __asm__("s_099f5884");
extern const char s_canNotInstantiate[] __asm__("s_099f58a0");
extern const char s_status[] __asm__("s_099f5908");
extern const char s_notAvailable[] __asm__("s_099f5910");
extern const char s_isJob[] __asm__("s_099f5924");
extern const char s_canNotCreateJob[] __asm__("s_099f5930");
extern const char s_isJobIdentifier[] __asm__("s_099f5954");
extern const char s_canNotInsertJob[] __asm__("s_099f5968");
extern const char s_jobFailed[] __asm__("s_099f597c");

CHeapLoadableMemory::CHeapLoadableMemory(CGdbLoader *loader, CHeapManagement *heap)
    : CHeapMemory(4), m_loader(loader), m_heap(heap)
{
    CGnTraceNull trace;
}

CHeapLoadableMemory::~CHeapLoadableMemory()
{
    CGnTraceNull trace;
}

int CHeapLoadableMemory::create(unsigned size, CHeapManagement &heap, CGdbLoader &loader, CHeapObjectPointer &heapLoadableMemory)
{
    CGnTraceScope trace(&traceCreate);
    CHeapLoadableMemory *memory = new (&heap, size) CHeapLoadableMemory(&loader, &heap);
    if (!memory) {
        GN_ASSERT(&traceCreate, GnError, 62, s_isCreated, (s_canNotInstantiate));
        return 0;
    }
    heapLoadableMemory.set(memory);
    return 1;
}

int CHeapLoadableMemory::load(unsigned long long offset, unsigned size)
{
    CGnTraceScope trace(&traceLoad);
    int status = m_loader->isAvailable(offset, size);
    if (!status) {
        GN_ASSERT(&traceLoad, GnError, 103, s_status, (s_notAvailable));
        return 0;
    }
    CHeapJobBase *job = createLoadJob(m_loader, offset, size, getMemory());
    if (!job) {
        GN_ASSERT(&traceLoad, GnError, 112, s_isJob, (s_canNotCreateJob));
        return 0;
    }
    unsigned jobIdentifier = m_heap->insertJob(job);
    if (!jobIdentifier) {
        GN_ASSERT(&traceLoad, GnError, 121, s_isJobIdentifier, (s_canNotInsertJob));
        job->freeJob();
        return 0;
    }
    job->start();
    status = m_heap->waitForJob(jobIdentifier, 0);
    m_heap->invalidateJobDataBuffer(jobIdentifier);
    if (!status) {
        GN_ASSERT(&traceLoad, GnError, 136, s_status, (s_jobFailed));
        return 0;
    }
    return 1;
}

void CHeapLoadableMemory::getDescription(char *description)
{
    CGnTraceNull trace;
    if (description)
        strcpy(description, s_heapLoadableMemory);
}
