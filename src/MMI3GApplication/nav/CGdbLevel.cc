/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN12CGHeapHandleC1Ev=0x080b8be0 _ZN12CGHeapObjectC2Eii=0x080b6a3c _ZN14SGdbLevelEntryC1Ev=0x08cae3b0 _ZN15CGHeapReferenceD2Ev=0x08cc48ec _ZN18CGdbClusterPointerC1ER12CGHeapHandle=0x08caec0c _ZN9CGdbLevelC1EP12CGdbDatabasei=0x08cae434 _ZTV9CGdbLevel=0x0981e06c sprintf=0x0804bf58 */
#include "atlasHeapObjects.h"

inline void *operator new(unsigned, void *memory) throw()
{
    return memory;
}

class CGdbDatabase {
public:
    int left() __asm__("FUN_08cb3a38");
    int bottom() __asm__("FUN_08cb3a40");
    int owner() const { return m_owner; }

private:
    int m_0[407];
    int m_owner;
};

extern const char levelNameFormat[] __asm__("s_0981e0b8");
extern "C" int sprintf(char *text, const char *format, ...);

SGdbLevelEntry::SGdbLevelEntry()
{
    m_0 = m_4 = 0;
    m_x = m_y = 0;
}

void CGdbLevel::setPosition(const int &index, short x, short y)
{
    m_entries[index].m_x = x;
    m_entries[index].m_y = y;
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

CGdbClusterPointer CGdbLevel::getCluster(int x, int y, int a, int b, int c)
{
    return getCluster(x + m_columns * y, a, b, c);
}

void CGdbLevel::getClusterBounds(int x, int y, CGdbDatabase *database, int &xMin, int &yMin, int &xMax, int &yMax)
{
    int width = m_clusterWidth << m_xShift;
    int height = m_clusterHeight << m_yShift;
    xMin = database->left() + x * width;
    yMin = database->bottom() + y * height;
    xMax = xMin + width;
    yMax = yMin + height;
}
