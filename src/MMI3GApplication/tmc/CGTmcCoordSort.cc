/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CGTmcCoordC2Ev=0x08d62498 _ZN12CTmcPositionC1Ev=0x080d4288 _ZN14CGTmcCoordSortC1EP16CTmcSharedMemoryji=0x08d63ad4 */
#include "CGTmcCoordSortVector.h"
#include "CTmcSharedMemory.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");

extern const char s_file[] __asm__("s_0983c7bc");

CGTmcCoordSort::CGTmcCoordSort(CTmcSharedMemory *memory, unsigned storageId, int updateType)
{
    CTmcPosition position;
    hbMemset(&position, 0, sizeof(position));
    memory->readPosition(storageId, 0, position);
    if (!position.isValid())
        memory->readPosition(storageId, 1, position);
    if (!position.isValid())
        hbAssertFailed(45, s_file);
    m_x = position.m_x;
    m_y = position.m_y;
    m_isEmpty = 0;
    m_storageId = storageId;
    m_updateType = updateType;
}

int CGTmcCoordSort::operator>(const CGTmcCoordSort &other) const
{
    if (m_x != other.m_x)
        return m_x > other.m_x;
    return m_storageId > other.m_storageId;
}
