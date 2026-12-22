/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN15CGHeapReferenceC2ER12CGHeapHandle=0x08cc48b4 _ZN15CGHeapReferenceC2ER12CGHeapHandleP14CGHeapListenerii=0x08cc48cc _ZN18CGdbClusterPointerC1ER12CGHeapHandle=0x08caec0c _ZN18CGdbClusterPointerC1ER12CGHeapHandleP14CGHeapListenerii=0x08caec18 */
#include "atlasHeapObjects.h"

CGdbClusterPointer::CGdbClusterPointer(CGHeapHandle &handle)
    : CGHeapReference(handle)
{
}

CGdbClusterPointer::CGdbClusterPointer(CGHeapHandle &handle, CGHeapListener *listener, int owner, int index)
    : CGHeapReference(handle, listener, owner, index)
{
}

int CGdbCluster::requestTile(const void *header, const void *level, CGHeapHandle &handle)
{
    int offsetSize;
    int tableSize;
    int headerSize;
    return requestTile(header, level, handle, &offsetSize, &tableSize, &headerSize);
}
