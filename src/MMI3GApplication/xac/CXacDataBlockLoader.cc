/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointer=0x08cc48b4 _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cc48cc _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointer=0x08cf0e38 _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf0e44 _ZTV19CXacDataBlockLoader=0x0982cb24 _ZN19CXacDataBlockLoaderC1EP6CXacDbPKciiit=0x08cf0e7c */
#include "CXacDataBlock.h"

CXacDataBlockPointer::CXacDataBlockPointer(CHeapObjectBasePointer *pointer) : CHeapObjectPointerBase(pointer)
{
}

CXacDataBlockPointer::CXacDataBlockPointer(CHeapObjectBasePointer *pointer, CHeapObjectLoader *loader,
                                           CHeapJobQueue *queue, void *context)
    : CHeapObjectPointerBase(pointer, loader, queue, context)
{
}

CXacDataBlockLoader::CXacDataBlockLoader(CXacDb *database, const char *fileName, int offset, int size, int subType,
                                         UInt16 featureAmount)
    : m_database(database), m_fileName(fileName), m_offset(offset), m_size(size), m_subType(subType),
      m_featureAmount(featureAmount)
{
}
