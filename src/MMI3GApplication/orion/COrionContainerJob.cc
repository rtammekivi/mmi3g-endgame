/* cflags: -gcc=3.4 -Os -fno-builtin -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN8CHeapJobC2Ev=0x08ca7748 _ZN26CHeapLoadableMemoryPointerD1Ev=0x08cc48ec _ZN12CHeapJobBase7waitJobEP6CMutex=0x080b7ea4 _ZTV18COrionContainerJob=0x09828e9c _ZN18COrionContainerJobC1ER14COrionDatabaseP11COrionIndex=0x08ce0b3c _ZN18COrionContainerJobC1ER14COrionDatabaseP11COrionIndex=0x08ce0b3c _ZN18COrionContainerJob7waitJobEP6CMutex=0x08ce0d14 _ZN18COrionContainerJob20invalidateDataBufferEv=0x08ce0cd4 memcmp=0x0804b44c */
#include "COrionContainerObject.h"

extern "C" int memcmp(const void *left, const void *right, unsigned size);

extern const CGnTraceContext traceCreate __asm__("d_09829388");
extern const CGnTraceContext traceWaitJob __asm__("d_09829394");
extern const char s_job[] __asm__("s_09829088");
extern const char s_canNotInstantiate[] __asm__("s_098290a0");
extern const char s_status[] __asm__("s_09829148");
extern const char s_canNotCreateMemory[] __asm__("s_09829150");
extern const char s_loadingFailed[] __asm__("s_09829174");
extern const char s_identification[] __asm__("s_09829190");
extern const char s_identificationMatches[] __asm__("s_0982919c");
extern const char s_identificationFailed[] __asm__("s_098291e4");
extern const char s_sizeMatches[] __asm__("s_09829210");
extern const char s_sizeFailed[] __asm__("s_09829204");
extern const char s_versionSupported[] __asm__("s_0982925c");
extern const char s_versionFailed[] __asm__("s_09829234");
extern const char s_canNotCreateObject[] __asm__("s_09829360");


COrionContainerJob::COrionContainerJob(COrionDatabase &database, COrionIndex *parent)
    : m_database(&database), m_parent(parent), m_offset(0), m_size(0), m_references(0)
{
    CGnTraceNull trace;
}

Bool COrionContainerJob::create(UInt64 offset, UInt32 size, COrionDatabase &database, COrionIndex *parent,
                  COrionContainerJob *&containerJob)
{
    CGnTraceScope trace(&traceCreate);
    containerJob = new COrionContainerJob(database, parent);
    if (!containerJob) {
        GN_ASSERT(&traceCreate, GnError, 81, s_job, (s_canNotInstantiate));
        return false;
    }
    containerJob->initialize(0, false);
    containerJob->m_offset = offset;
    containerJob->m_size = size;
    return true;
}

void COrionContainerJob::invalidateDataBuffer()
{
    CGnTraceNull trace;
    if (--m_references == 0)
        delete this;
}

bool COrionContainerJob::waitJob(CMutex *unlockBefore)
{
    CGnTraceScope trace(&traceWaitJob);
    CHeapLoadableMemoryPointer memory;
    const short &jobId = reinterpret_cast<const short &>(m_jobId);
    if (static_cast<short>(m_pointer->m_loadJobId) != jobId)
        return CHeapJobBase::waitJob(unlockBefore);
    if (++m_references > 1)
        return CHeapJobBase::waitJob(unlockBefore);
    if (unlockBefore)
        unlockBefore->unlock();
    do {
        if (!createLoadableMemory(m_size, m_database->m_management, m_database->m_loadManagement, memory)) {
            GN_ASSERT(&traceWaitJob, GnError, 155, s_status, (s_canNotCreateMemory));
            break;
        }
        if (!loadMemory(memory.m_object, m_offset, m_size)) {
            GN_ASSERT(&traceWaitJob, GnError, 164, s_status, (s_loadingFailed));
            break;
        }
        SOrionDatabaseContainer *data = static_cast<SOrionDatabaseContainer *>(memory->getMemory());
        if (memcmp(data->m_identification, s_identification, 10) != 0) {
            if (memcmp(data->m_identification, s_identification, 10) != 0)
                GN_ASSERT(&traceWaitJob, GnError, 173, s_identificationMatches,
                          (s_identificationFailed));
            break;
        }
        if (data->m_size != m_size) {
            GN_ASSERT(&traceWaitJob, GnError, 180, s_sizeMatches, (s_sizeFailed));
            break;
        }
        if (!ORION_VERSION_SUPPORTED(data->m_version)) {
            if (!ORION_VERSION_SUPPORTED(data->m_version))
                GN_ASSERT(&traceWaitJob, GnError, 187, s_versionSupported,
                          (s_versionFailed, data->m_version.m_major, data->m_version.m_minor,
                           data->m_version.m_revision));
            break;
        }
        COrionContainerObject *object;
        if (!COrionContainerObject::create(memory, *m_database, m_parent, m_pointer, object)) {
            GN_ASSERT(&traceWaitJob, GnError, 196, s_status, (s_canNotCreateObject));
            break;
        }
        object->addReference();
        m_object = object;
        m_jobQueue->finishJob(m_jobId, 0);
        return true;
    } while (false);
    if (m_parent)
        m_parent->m_childAmount--;
    m_jobQueue->finishJob(m_jobId, 5);
    return false;
}
