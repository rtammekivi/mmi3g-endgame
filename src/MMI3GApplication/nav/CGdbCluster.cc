/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CGHeapReferenceC2ER12CGHeapHandle=0x08cc48b4 _ZN15CGHeapReferenceC2ER12CGHeapHandleP14CGHeapListenerii=0x08cc48cc _ZN18CGdbClusterPointerC1ER12CGHeapHandle=0x08caec0c _ZN18CGdbClusterPointerC1ER12CGHeapHandleP14CGHeapListenerii=0x08caec18 */
#include "../hb/CGHydraServer.h"
#include "atlasHeapObjects.h"
#include "CGdbDatabase.h"
#include "gdbCheck.h"

extern const CGTraceInfo headerInfo __asm__("d_0981ed4c");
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
