/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN15CGHeapReferenceC1ERKS_=0x08cc4888 _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN18CAtlasContainerJob7executeEP11CGHeapMutex=0x08ca777c */
#include "atlasHeapObjects.h"
#include "CAtlasContainerJob.h"

struct SAtlasContainerHeader {
    int m_count;
    int m_4;
    int m_tableOffset;
};

struct SAtlasSurfaceData {
    SAtlasSurfaceData() : m_entry(0) {}

    const char *m_container;
    const char *m_entry;
};

static inline CAtlasSurfaceModule *moduleOf(const CGHeapReference &source)
{
    return reinterpret_cast<CAtlasSurfaceModule *>(source.get());
}

int CAtlasContainerJob::execute(CGHeapMutex *mutex)
{
    CGHydraScope scope;
    int result = 1;
    CAtlasSurfaceTile *tile = 0;
    if (static_cast<short>(m_owner->m_token) != static_cast<short>(m_token))
        return waitJob(mutex);
    if (m_isDone)
        return waitJob(mutex);
    m_isDone = 1;
    if (mutex)
        mutex->unlock();
    CGHeapReference container;
    result = moduleOf(m_source)->container().get()->loadContainer(m_key, container, 1);
    if (result) {
        result = container.isUsed();
        if (result) {
            const char *data = reinterpret_cast<const char *>(container.get()) + 36;
            result = data != 0;
            if (result) {
                const SAtlasContainerHeader *header = reinterpret_cast<const SAtlasContainerHeader *>(data + 0x1dc);
                result = header->m_count == 1;
                if (result) {
                    SAtlasSurfaceData surface;
                    surface.m_container = data;
                    surface.m_entry = data + *reinterpret_cast<const int *>(data + header->m_tableOffset);
                    result = CAtlasSurfaceTile::create(&surface, m_key, moduleOf(m_source)->limit(), moduleOf(m_source)->container().get()->owner(),
                                                       reinterpret_cast<CGHeapHandle *>(m_owner), tile);
                }
            }
        }
    }
    if (result) {
        tile->setLoaded();
        m_result = tile;
        m_queue->reply(m_token, 0);
    } else {
        m_queue->reply(m_token, 2);
    }
    return result;
}
