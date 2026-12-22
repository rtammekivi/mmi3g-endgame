/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGHeapHandleC1Ev=0x080b8be0 _ZN12CGHeapObjectC2EiP12CGHeapHandle=0x080b6a3c _ZN14SGdbLevelEntryC1Ev=0x08cae3b0 _ZN15CGHeapReferenceC2ERKS_=0x08cc4888 _ZN15CGHeapReferenceD2Ev=0x08cc48ec _ZN18CGdbClusterPointerC1ER12CGHeapHandle=0x08caec0c _ZN18CGdbClusterPointerC1ER12CGHeapHandleP14CGHeapListenerii=0x08caec18 _ZN9CGdbLevel10loadObjectER12CGHeapHandlej=0x08cae6bc _ZN9CGdbLevelC1EP12CGdbDatabasei=0x08cae434 _ZTV9CGdbLevel=0x0981e06c __sdivsi3_i4=0x08048e3c sprintf=0x0804bf58 */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"
#include "CGdbDatabase.h"

inline void *operator new(unsigned, void *memory) throw()
{
    return memory;
}

extern const CGTraceInfo loadObjectInfo __asm__("d_0981e31c");
extern const char handleCondition[] __asm__("s_0981e154");
extern const char parameterText[] __asm__("s_0981e170");
extern const char levelNameFormat[] __asm__("s_0981e0b8");
extern "C" int sprintf(char *text, const char *format, ...);

SGdbLevelEntry::SGdbLevelEntry()
{
    m_0 = m_4 = 0;
    m_blockCount = m_byteCount = 0;
}

void CGdbLevel::setSize(const int &index, short blockCount, short byteCount)
{
    m_entries[index].m_blockCount = blockCount;
    m_entries[index].m_byteCount = byteCount;
}

CGdbLevel::CGdbLevel(CGdbDatabase *database, int clusterCount)
    : CGHeapObject(6, 0), m_database(database)
{
    m_clusterCount = clusterCount;
    for (int i = 0; i < m_clusterCount; i++) {
        if (i)
            new (&m_entries[i].m_handle) CGHeapHandle;
    }
}

CGdbLevel *CGdbLevel::create(CGdbDatabase *database, int clusterCount)
{
    return new (database->owner(), clusterCount * sizeof(SGdbLevelEntry) - sizeof(SGdbLevelEntry)) CGdbLevel(database, clusterCount);
}

void CGdbLevel::releaseClusters()
{
    for (int i = 0; i < m_clusterCount; i++) {
        CGdbClusterPointer cluster(m_entries[i].m_handle);
        if (cluster.isUsed()) {
            reinterpret_cast<CGdbCluster *>(cluster.get())->releaseTiles();
            cluster.assign(CGdbClusterPointer());
            m_entries[i].m_handle.release();
        }
    }
}

void CGdbLevel::formatName(char *text)
{
    if (text)
        sprintf(text, levelNameFormat, m_number);
}

CGdbClusterPointer CGdbLevel::getCluster(int index, int isLocked, CGdbDatabase *database, int *state)
{
    if (state)
        *state = 1;
    if (index < 0 || index >= m_clusterCount)
        return CGdbClusterPointer();
    SGdbLevelEntry &entry = m_entries[index];
    if (isLocked) {
        CGdbClusterPointer cluster(entry.m_handle, this, database->owner(), index);
        if (state && !cluster.isUsed())
            *state = 0;
        return cluster;
    }
    CGdbClusterPointer cluster(entry.m_handle);
    if (state && !cluster.isUsed())
        *state = CGdbCluster::requestHeader(database, &entry, this, entry.m_0);
    return cluster;
}

CGdbClusterPointer CGdbLevel::getCluster(int x, int y, int isLocked, CGdbDatabase *database, int *state)
{
    return getCluster(x + m_columns * y, isLocked, database, state);
}

void CGdbLevel::getClusterBounds(int x, int y, CGdbDatabase *database, int &xMin, int &yMin, int &xMax, int &yMax) const
{
    int width = m_clusterWidth << m_xShift;
    int height = m_clusterHeight << m_yShift;
    xMin = database->left() + x * width;
    yMin = database->bottom() + y * height;
    xMax = xMin + width;
    yMax = yMin + height;
}

int CGdbLevel::loadObject(CGHeapHandle &handle, unsigned index)
{
    CGTraceScope scope(&loadObjectInfo);
    int isLoaded = 0;
    SGdbLevelEntry *entry = &m_entries[index];
    if (&handle != &entry->m_handle)
        CGCHECK(2, &loadObjectInfo, 182, handleCondition, (parameterText));
    CGTraceMark mark;
    int position = index;
    int row = position / m_columns;
    int column = position % m_columns;
    if (CGdbCluster::create(m_database, entry, this, entry->m_0, column, row)) {
        isLoaded = handle.waitForRequest(m_database->owner());
        handle.finishRequest();
    }
    return isLoaded;
}
