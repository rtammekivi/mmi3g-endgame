/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointer=0x08cc48b4 _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cc48cc _ZN22CHeapObjectPointerBaseD2Ev=0x08cc48ec _ZN22CHeapObjectPointerBaseC2ERKS_=0x08cc4888 _ZN13CXacFePointerC1Ev=0x08cf17b0 _ZN13CXacFePointerC1EP22CHeapObjectBasePointer=0x08cf17b8 _ZN13CXacFePointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf17c4 _ZN21CXacLayerGroupPointerC1Ev=0x08cf17d0 _ZN21CXacLayerGroupPointerC1EP22CHeapObjectBasePointer=0x08cf17d8 _ZN21CXacLayerGroupPointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf17e4 */
#include "CXacDb.h"

CXacFePointer::CXacFePointer(CHeapObjectBasePointer *pointer) : CHeapObjectPointerBase(pointer)
{
}

CXacFePointer::CXacFePointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader,
                             CHeapJobQueue *queue, void *context)
    : CHeapObjectPointerBase(pointer, loader, queue, context)
{
}

CXacLayerGroupPointer::CXacLayerGroupPointer(CHeapObjectBasePointer *pointer) : CHeapObjectPointerBase(pointer)
{
}

CXacLayerGroupPointer::CXacLayerGroupPointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader,
                                             CHeapJobQueue *queue, void *context)
    : CHeapObjectPointerBase(pointer, loader, queue, context)
{
}
