/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN13CGHeapRequestC2Ev=0x08ca7748 _ZN15CGHeapReferenceC1ERKS_=0x08cc4888 _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN17CAtlasSurfaceTileC1EP12CGHeapHandle=0x08ca7a5c _ZN18CAtlasContainerJob7destroyEv=0x08ca775c _ZN18CAtlasContainerJobC1E15CGHeapReferencey=0x08ca796c _ZTV18CAtlasContainerJob=0x098163ac _Znwj=0x0807e738 */
#include "atlasHeapObjects.h"
#include "CAtlasContainerJob.h"

int surfaceDataSize(SAtlasSurfaceData *data, int limit) __asm__("FUN_0924a9f0");
int unpackSurfaceData(SAtlasSurfaceData *data, unsigned long long key, int limit, void *samples) __asm__("FUN_0924b100");
void *operator new(unsigned size) throw();

void CAtlasContainerJob::destroy()
{
    CGHydraScope scope;
    delete this;
}

CAtlasContainerJob::CAtlasContainerJob(CGHeapReference source, unsigned long long key)
    : m_source(source), m_key(key), m_isDone(0)
{
    CGHydraScope scope;
}

int CAtlasContainerJob::create(unsigned long long key, CGHeapReference source, CAtlasContainerJob *&job)
{
    CGHydraScope scope;
    job = new CAtlasContainerJob(source, key);
    int isCreated = job != 0;
    if (isCreated)
        job->start(0, 0);
    return isCreated;
}

int CAtlasSurfaceTile::create(SAtlasSurfaceData *data, unsigned long long key, int limit, int owner, CGHeapHandle *handle, CAtlasSurfaceTile *&tile)
{
    CGHydraScope scope;
    int size = surfaceDataSize(data, limit);
    int isCreated = size != 0;
    if (isCreated) {
        CAtlasSurfaceTile *created = new (owner, size) CAtlasSurfaceTile(handle);
        tile = created;
        isCreated = created != 0;
        if (isCreated)
            isCreated = unpackSurfaceData(data, key, limit, created + 1);
    }
    return isCreated;
}
