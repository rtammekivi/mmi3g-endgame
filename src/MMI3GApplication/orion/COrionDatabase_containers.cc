/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointer=0x08cc48b4 _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cc48cc _ZN22CHeapObjectPointerBaseD2Ev=0x08cc48ec */
#include "COrionHeapObjects.h"

Bool COrionDatabase::getContainersInRange(UInt64 from, IOrionContainerVisitor *visitor, UInt64 to)
{
    CGnTraceNull trace;
    SOrionLoadContext context(&m_index, 0);
    COrionIndexPointer index(&m_index.m_pointer, &m_indexLoader, m_management, &context);
    if (!index.get())
        return false;
    return index->getContainersInRange(from, visitor, to);
}

Bool COrionDatabase::getContainer(UInt64 container, COrionContainerPointer &pointer, Bool wait)
{
    CGnTraceNull trace;
    COrionIndexPointer index;
    if (wait) {
        SOrionLoadContext context(&m_index, 0);
        index = COrionIndexPointer(&m_index.m_pointer, &m_indexLoader, m_management, &context);
    } else {
        index = COrionIndexPointer(&m_index.m_pointer);
    }
    if (!index.get())
        return false;
    return index->getContainer(container, pointer, wait);
}
