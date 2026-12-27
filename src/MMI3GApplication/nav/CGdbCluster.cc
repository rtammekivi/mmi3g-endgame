/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGdbClusterC1EP12CGdbDatabaseP14SGdbLevelEntryPK9CGdbLeveliiii=0x08caec3c _ZN15CGHeapReferenceC2ER12CGHeapHandle=0x08cc48b4 _ZN15CGHeapReferenceC2ER12CGHeapHandleP14CGHeapListenerii=0x08cc48cc _ZN18CGdbClusterPointerC1ER12CGHeapHandle=0x08caec0c _ZN18CGdbClusterPointerC1ER12CGHeapHandleP14CGHeapListenerii=0x08caec18 */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"
#include "CGdbDatabase.h"
#include "gdbCheck.h"

extern const CGTraceInfo headerInfo __asm__("d_0981ed4c");
extern const CGTraceInfo createInfo __asm__("d_0981ed58");
extern const char jobText[] __asm__("s_0981e578");
extern const char jobCondition[] __asm__("s_0981e584");
extern const char indexCondition[] __asm__("s_0981e504");
extern const char indexText[] __asm__("s_0981e540");

CGdbClusterPointer::CGdbClusterPointer(CGHeapHandle &handle)
    : CGHeapReference(handle)
{
}

CGdbClusterPointer::CGdbClusterPointer(CGHeapHandle &handle, CGHeapListener *listener, int owner, int index)
    : CGHeapReference(handle, listener, owner, index)
{
}

int CGdbCluster::requestHeader(CGdbDatabase *database, const SGdbLevelEntry *entry, const CGdbLevel *level, int position)
{
    int indexKind;
    int tileCount;
    int size;
    return requestHeader(database, entry, level, position, &indexKind, &tileCount, &size);
}

SGdbClusterTile *CGdbCluster::tileHeader(int index)
{
    GDB_CHECK(index >= 0 && index < m_count, &headerInfo, 126, indexCondition, (indexText));
    int isValid = (m_tiles != 0) & (index >= 0);
    if (isValid)
        return &m_tiles[index];
    return 0;
}

int CGdbCluster::findTile(int id, int isExact, CGdbDatabase *database)
{
    int number = 0;
    int x = static_cast<unsigned short>(id);
    int upper = static_cast<unsigned>(id) >> 16;
    int y = upper;
    if (id < 0) {
        if (static_cast<unsigned>(id) >> 30 & 1) {
            number = x >> 8;
            x &= 255;
            y = upper & 255;
        } else {
            number = x >> 12;
            x &= 4095;
            y = upper & 4095;
        }
    } else if (static_cast<unsigned>(id) >> 15 & 1) {
        number = 1;
        x &= 32767;
    }
    const CGdbLevel *level = database->level(number);
    int index = 0;
    if (level)
        index = findTile(x - (m_column << level->m_xShift), y - (m_row << level->m_yShift), isExact);
    return index;
}

CGdbCluster *CGdbCluster::create(CGdbDatabase *database, SGdbLevelEntry *entry, const CGdbLevel *level, int position, int column, int row)
{
    CGTraceScope scope(&createInfo);
    CGTraceMark mark;
    int blockCount = entry->m_blockCount;
    int indexKind;
    int indexSize;
    int size;
    if (!requestHeader(database, entry, level, position, &indexKind, &indexSize, &size))
        return 0;
    int allocationSize = indexSize + blockCount * sizeof(SGdbClusterTile) + entry->m_byteCount;
    CGdbCluster *cluster = new (database->owner(), allocationSize) CGdbCluster(database, entry, level, column, row, indexKind, 0);
    if (!cluster)
        return 0;
    char *data = cluster->data() + blockCount * sizeof(SGdbClusterTile) + entry->m_byteCount;
    cluster->setLoaded();
    CGHeapRequest *job = database->readerPool()->createJob(position, 0, size, data - size);
    if (job) {
        if (!entry->m_handle.startRequest(job, database->owner(), cluster)) {
            cluster->unlock();
            cluster = 0;
        }
    } else {
        CGCHECK(2, &createInfo, 188, jobCondition, (jobText));
        cluster->unlock();
        cluster = 0;
    }
    return cluster;
}

int CGdbCluster::requestHeader(CGdbDatabase *database, const SGdbLevelEntry *const entry, const CGdbLevel *const level, int position, int *indexKind, int *const tileCount, int *const size)
{
    int count = entry->m_blockCount;
    *indexKind = 0;
    if (count > 255)
        *indexKind = 1;
    if (count > 65535)
        *indexKind = 2;
    *tileCount = 1 << (level->m_xShift + level->m_yShift + *indexKind);
    if (level->hasLayers())
        *tileCount += *tileCount;
    *size = count * database->blockSize() + entry->m_byteCount;
    return database->readerPool()->request(position, 0, *size);
}
