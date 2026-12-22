/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGHeapLockC1EP11CGHeapMutex=0x080b8bb8 _ZN10CGHeapLockD1Ev=0x080b8b88 _ZN12CGHeapHandleC1Ev=0x080b8be0 _ZN12CGHeapObjectC2EiP12CGHeapHandle=0x080b6a3c _ZN15CGHeapReferenceC1ER12CGHeapHandleP14CGHeapListenerii=0x08cc48cc _ZN15CGHeapReferenceC1ERKS_=0x08cc4888 _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN18CAtlasSurfaceLevel10loadObjectER12CGHeapHandlej=0x08ca721c _ZN18CAtlasSurfaceLevelC1E15CGHeapReferenceii=0x08ca73ec _ZTV18CAtlasSurfaceLevel=0x0981615c */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"
#include "CAtlasContainerJob.h"

struct SSurfaceCandidate {
    unsigned m_index;
    int m_lastAccess;
};

extern const CGTraceInfo loadObjectInfo __asm__("d_0981637c");
extern const CGTraceInfo getTileInfo __asm__("d_09816388");
extern const SSurfaceCandidate noCandidate __asm__("d_0981633c");
extern const char falseCondition[] __asm__("s_09816344");
extern const char noEntryText[] __asm__("s_0981634c");

CAtlasSurfaceLevel::CAtlasSurfaceLevel(CGHeapReference source, int owner, int index)
    : CGHeapObject(42, 0), m_owner(owner), m_source(source), m_index(index)
{
    CGHydraScope scope;
    for (unsigned i = 0; i < ENTRIES; i++) {
        m_entries[i].clear();
    }
}

int CAtlasSurfaceLevel::loadObject(CGHeapHandle &handle, unsigned index)
{
    CGTraceScope scope(&loadObjectInfo);
    int isLoaded = index < ENTRIES && module()->container().get();
    if (isLoaded) {
        unsigned long long key = m_entries[index].m_key;
        int owner = module()->container().get()->owner();
        CAtlasContainerJob *job = 0;
        isLoaded = CAtlasContainerJob::create(key, m_source, job);
        isLoaded &= job != 0;
        if (isLoaded) {
            isLoaded = handle.startRequest(job, owner, 0);
            if (isLoaded) {
                isLoaded = handle.waitForRequest(owner);
                if (isLoaded)
                    handle.finishRequest();
            }
        }
        job->destroy();
    }
    return isLoaded;
}

int CAtlasSurfaceLevel::getTile(unsigned long long key, CGHeapReference &tile)
{
    CGTraceScope scope(&getTileInfo);
    CGHeapLock lock(&atlasHeapMutex);
    unsigned i;
    for (i = 0; i < ENTRIES; i++) {
        SAtlasSurfaceEntry &entry = m_entries[i];
        if (entry.holds(key)) {
            acquire(lock, entry, i, tile);
            return 1;
        }
    }
    SSurfaceCandidate oldest = noCandidate;
    for (i = 0; i < ENTRIES; i++) {
        SAtlasSurfaceEntry &entry = m_entries[i];
        if (!entry.isLoading()) {
            CGHeapObject *object = entry.object();
            if (!object) {
                if (!entry.isPending()) {
                    oldest.m_index = i;
                    break;
                }
            } else if (object->isReleasable()) {
                int lastAccess = object->lastAccess();
                if (lastAccess < oldest.m_lastAccess) {
                    oldest.m_index = i;
                    oldest.m_lastAccess = lastAccess;
                }
            }
        }
    }
    if (oldest.m_index < ENTRIES) {
        m_entries[oldest.m_index].m_key = key;
        m_entries[oldest.m_index].m_handle.release();
        acquire(lock, m_entries[oldest.m_index], oldest.m_index, tile);
        return 1;
    }
    CGCHECK(2, &getTileInfo, 249, falseCondition, (noEntryText));
    return 0;
}
