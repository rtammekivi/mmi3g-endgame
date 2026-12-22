/* cflags: -gcc=3.4 -Os -fno-builtin -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN8CHeapJobC2Ev=0x08ca7748 _ZN26CHeapLoadableMemoryPointerD1Ev=0x08cc48ec _ZN12CHeapJobBase7waitJobEP6CMutex=0x080b7ea4 _ZTV14COrionIndexJob=0x098293a0 _ZN14COrionIndexJobC1ER14COrionDatabaseP11COrionIndex=0x08ce1080 _ZN14COrionIndexJobC1ER14COrionDatabaseP11COrionIndex=0x08ce1080 _ZN14COrionIndexJob7waitJobEP6CMutex=0x08ce1258 _ZN14COrionIndexJob20invalidateDataBufferEv=0x08ce1218 memcmp=0x0804b44c */
#include "COrionJobs.h"

extern "C" int memcmp(const void *left, const void *right, unsigned size);

extern const CGnTraceContext traceCreate __asm__("d_09829818");
extern const CGnTraceContext traceWaitJob __asm__("d_09829824");
extern const char s_job[] __asm__("s_0982956c");
extern const char s_canNotInstantiate[] __asm__("s_09829580");
extern const char s_status[] __asm__("s_09829618");
extern const char s_canNotCreateMemory[] __asm__("s_09829620");
extern const char s_loadingFailed[] __asm__("s_09829644");
extern const char s_identification[] __asm__("s_0982965c");
extern const char s_identificationMatches[] __asm__("s_09829664");
extern const char s_identificationFailed[] __asm__("s_098296a4");
extern const char s_sizeMatches[] __asm__("s_098296cc");
extern const char s_sizeFailed[] __asm__("s_098296c0");
extern const char s_versionSupported[] __asm__("s_09829710");
extern const char s_versionFailed[] __asm__("s_098296ec");
extern const char s_canNotCreateObject[] __asm__("s_098297fc");


COrionIndexJob::COrionIndexJob(COrionDatabase &database, COrionIndex *parent)
    : m_database(&database), m_parent(parent), m_offset(0), m_size(0), m_references(0)
{
    CGnTraceNull trace;
}

Bool COrionIndexJob::create(UInt64 offset, UInt32 size, COrionDatabase &database, COrionIndex *parent,
                  COrionIndexJob *&indexJob)
{
    CGnTraceScope trace(&traceCreate);
    indexJob = new COrionIndexJob(database, parent);
    if (!indexJob) {
        GN_ASSERT(&traceCreate, GnError, 80, s_job, (s_canNotInstantiate));
        return false;
    }
    indexJob->initialize(0, false);
    indexJob->m_offset = offset;
    indexJob->m_size = size;
    return true;
}

void COrionIndexJob::invalidateDataBuffer()
{
    CGnTraceNull trace;
    if (--m_references == 0)
        delete this;
}

bool COrionIndexJob::waitJob(CMutex *unlockBefore)
{
    CGnTraceScope trace(&traceWaitJob);
    CHeapLoadableMemoryPointer memory;
    if (static_cast<short>(m_pointer->m_loadJobId) != static_cast<short>(m_jobId))
        return CHeapJobBase::waitJob(unlockBefore);
    if (++m_references > 1)
        return CHeapJobBase::waitJob(unlockBefore);
    if (unlockBefore)
        unlockBefore->unlock();
    do {
        if (!createLoadableMemory(m_size, m_database->m_management, m_database->m_loadManagement, memory)) {
            GN_ASSERT(&traceWaitJob, GnError, 154, s_status, (s_canNotCreateMemory));
            break;
        }
        if (!loadMemory(memory.m_object, m_offset, m_size)) {
            GN_ASSERT(&traceWaitJob, GnError, 163, s_status, (s_loadingFailed));
            break;
        }
        SOrionDatabaseIndex *data = static_cast<SOrionDatabaseIndex *>(memory->getMemory());
        if (memcmp(data->m_identification, s_identification, 6) != 0) {
            if (memcmp(data->m_identification, s_identification, 6) != 0)
                GN_ASSERT(&traceWaitJob, GnError, 172, s_identificationMatches,
                          (s_identificationFailed));
            break;
        }
        if (data->m_size != m_size) {
            GN_ASSERT(&traceWaitJob, GnError, 179, s_sizeMatches, (s_sizeFailed));
            break;
        }
        if (!ORION_VERSION_SUPPORTED(data->m_version)) {
            if (!ORION_VERSION_SUPPORTED(data->m_version))
                GN_ASSERT(&traceWaitJob, GnError, 186, s_versionSupported,
                          (s_versionFailed, data->m_version.m_major, data->m_version.m_minor,
                           data->m_version.m_revision));
            break;
        }
        COrionIndex *object;
        if (!COrionIndex::create(*data, *m_database, m_parent, m_pointer, object)) {
            GN_ASSERT(&traceWaitJob, GnError, 195, s_status, (s_canNotCreateObject));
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
