/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: __ashldi3=0x08048cec __ashrdi3=0x0804ac88 __lshrdi3=0x093caae0 _ZNK21CByteBitDecompressionIL5EType35EE4readEPvj=0x08cedef8 _ZNK21CByteBitDecompressionIL5EType35EE4readEPvjj=0x08cedfcc _ZN21CByteBitDecompressionIL5EType35EE6s_readE=0x0982b588 _ZN21CByteBitDecompressionIL5EType35EE11s_readArrayE=0x0982b594 _ZNK21CByteBitDecompressionIL5EType36EE4readEPvj=0x08cedd40 _ZNK21CByteBitDecompressionIL5EType36EE4readEPvjj=0x08cede14 _ZN21CByteBitDecompressionIL5EType36EE6s_readE=0x0982b570 _ZN21CByteBitDecompressionIL5EType36EE11s_readArrayE=0x0982b57c _ZNK21CByteBitDecompressionIL5EType37EE4readEPvj=0x08cedb88 _ZNK21CByteBitDecompressionIL5EType37EE4readEPvjj=0x08cedc5c _ZN21CByteBitDecompressionIL5EType37EE6s_readE=0x0982b558 _ZN21CByteBitDecompressionIL5EType37EE11s_readArrayE=0x0982b564 _ZNK21CByteBitDecompressionIL5EType38EE4readEPvj=0x08ced87c _ZNK21CByteBitDecompressionIL5EType38EE4readEPvjj=0x08ced9f4 _ZN21CByteBitDecompressionIL5EType38EE6s_readE=0x0982b540 _ZN21CByteBitDecompressionIL5EType38EE11s_readArrayE=0x0982b54c _ZNK21CByteBitDecompressionIL5EType51EE4readEPvj=0x08ced0cc _ZNK21CByteBitDecompressionIL5EType51EE4readEPvjj=0x08ced1a0 _ZN21CByteBitDecompressionIL5EType51EE6s_readE=0x0982b4f8 _ZN21CByteBitDecompressionIL5EType51EE11s_readArrayE=0x0982b504 _ZNK21CByteBitDecompressionIL5EType52EE4readEPvj=0x08cecf14 _ZNK21CByteBitDecompressionIL5EType52EE4readEPvjj=0x08cecfe8 _ZN21CByteBitDecompressionIL5EType52EE6s_readE=0x0982b4e0 _ZN21CByteBitDecompressionIL5EType52EE11s_readArrayE=0x0982b4ec _ZNK21CByteBitDecompressionIL5EType53EE4readEPvj=0x08cecd5c _ZNK21CByteBitDecompressionIL5EType53EE4readEPvjj=0x08cece30 _ZN21CByteBitDecompressionIL5EType53EE6s_readE=0x0982b4c8 _ZN21CByteBitDecompressionIL5EType53EE11s_readArrayE=0x0982b4d4 _ZNK21CByteBitDecompressionIL5EType54EE4readEPvj=0x08ceca50 _ZNK21CByteBitDecompressionIL5EType54EE4readEPvjj=0x08cecbc8 _ZN21CByteBitDecompressionIL5EType54EE6s_readE=0x0982b4b0 _ZN21CByteBitDecompressionIL5EType54EE11s_readArrayE=0x0982b4bc */
#include "COrionDecompression.h"

template void CByteBitDecompression<Type_UInt8>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_UInt8>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CByteBitDecompression<Type_UInt16>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_UInt16>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CByteBitDecompression<Type_UInt32>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_UInt32>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CByteBitDecompression<Type_UInt64>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_UInt64>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CByteBitDecompression<Type_Int8>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_Int8>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CByteBitDecompression<Type_Int16>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_Int16>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CByteBitDecompression<Type_Int32>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_Int32>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CByteBitDecompression<Type_Int64>::read(void *memory, unsigned iOffset) const;
template void CByteBitDecompression<Type_Int64>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
