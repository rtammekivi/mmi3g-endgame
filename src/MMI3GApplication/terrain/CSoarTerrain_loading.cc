/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/terrain */
/* asmtree-syms: _ZN21CSoarTerrainContainerC1EP22CHeapObjectBasePointeryy=0x08cf0b58 */
#include "CSoarTerrain.h"
#include "CHeapJobBase.h"

extern const CGnTraceContext traceLoadObject __asm__("d_0982ba74");
extern const char s_loading[] __asm__("s_0982b8fc");
extern const char s_referenceAdded[] __asm__("s_0982b924");
extern const char s_jobCreated[] __asm__("s_0982b934");
extern const char s_startingJob[] __asm__("s_0982b948");
extern const char s_loadingComplete[] __asm__("s_0982b95c");

Bool CSoarTerrain::loadObject(CHeapObjectBasePointer *pointer, void *context)
{
    CGnTraceScope trace(&traceLoadObject);
    SSoarTerrainEntry &entry = m_entries[reinterpret_cast<UInt32>(context)];
    UInt32 size = m_sampleAmount * 8;
    UInt64 offset = m_header.getDataOffset() + entry.m_index * size;
    GN_TRACE(&traceLoadObject, GnInfo, (s_loading, m_sampleAmount, offset));
    if (!m_loader->isLoadable(offset, size))
        return false;
    CSoarTerrainContainer *container = new (m_heap, size)
        CSoarTerrainContainer(pointer, entry.m_index * m_sampleAmount, m_sampleAmount);
    if (!container)
        return false;
    container->addReference();
    GN_TRACE(&traceLoadObject, GnInfo, (s_referenceAdded, m_sampleAmount, offset));
    CHeapJobBase *job = createSingleFileJob(m_loader, offset, size, container + 1);
    if (!job) {
        container->release();
        return false;
    }
    GN_TRACE(&traceLoadObject, GnInfo, (s_jobCreated, m_sampleAmount, offset));
    bool isStarted = pointer->startLoading(job, m_heap, container);
    GN_TRACE(&traceLoadObject, GnInfo, (s_startingJob, m_sampleAmount, offset));
    if (!isStarted) {
        container->release();
        return false;
    }
    Bool isLoaded = pointer->waitForLoading(m_heap);
    pointer->lock();
    GN_TRACE(&traceLoadObject, GnInfo, (s_loadingComplete, m_sampleAmount, offset));
    return isLoaded;
}
