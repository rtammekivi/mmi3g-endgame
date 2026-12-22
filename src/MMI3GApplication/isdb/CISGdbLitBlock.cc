/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN12CISLitCursorC1Ev=0x08cc71b4 _ZN14CISGdbLitBlockC1EP22CHeapObjectBasePointerijh=0x08cc71c0 _ZTV14CISGdbLitBlock=0x09827a0c */
#include "CISGdbLitDirectory.h"

CISGdbLitBlock::CISGdbLitBlock(CHeapObjectBasePointer *pointer, int dataSize, unsigned compressedSize,
                               unsigned char compression)
    : CHeapObject(14, pointer)
{
    m_dataSize = dataSize;
    m_data = (char *)(this + 1);
    m_packing = compressedSize | compression << 24;
}
