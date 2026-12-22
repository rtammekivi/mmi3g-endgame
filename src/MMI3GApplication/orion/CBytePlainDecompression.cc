/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: __ashldi3=0x08048cec _ZNK23CBytePlainDecompressionIL5EType35EE4readEPvj=0x08cefad4 _ZNK23CBytePlainDecompressionIL5EType35EE4readEPvjj=0x08cefb94 _ZN23CBytePlainDecompressionIL5EType35EE6s_readE=0x0982b6a8 _ZN23CBytePlainDecompressionIL5EType35EE11s_readArrayE=0x0982b6b4 _ZNK23CBytePlainDecompressionIL5EType36EE4readEPvj=0x08cef940 _ZNK23CBytePlainDecompressionIL5EType36EE4readEPvjj=0x08cefa00 _ZN23CBytePlainDecompressionIL5EType36EE6s_readE=0x0982b690 _ZN23CBytePlainDecompressionIL5EType36EE11s_readArrayE=0x0982b69c _ZNK23CBytePlainDecompressionIL5EType37EE4readEPvj=0x08cef7a8 _ZNK23CBytePlainDecompressionIL5EType37EE4readEPvjj=0x08cef868 _ZN23CBytePlainDecompressionIL5EType37EE6s_readE=0x0982b678 _ZN23CBytePlainDecompressionIL5EType37EE11s_readArrayE=0x0982b684 _ZNK23CBytePlainDecompressionIL5EType38EE4readEPvj=0x08cef500 _ZNK23CBytePlainDecompressionIL5EType38EE4readEPvjj=0x08cef648 _ZN23CBytePlainDecompressionIL5EType38EE6s_readE=0x0982b660 _ZN23CBytePlainDecompressionIL5EType38EE11s_readArrayE=0x0982b66c _ZNK23CBytePlainDecompressionIL5EType51EE4readEPvj=0x08ceeddc _ZNK23CBytePlainDecompressionIL5EType51EE4readEPvjj=0x08ceee9c _ZN23CBytePlainDecompressionIL5EType51EE6s_readE=0x0982b618 _ZN23CBytePlainDecompressionIL5EType51EE11s_readArrayE=0x0982b624 _ZNK23CBytePlainDecompressionIL5EType52EE4readEPvj=0x08ceec48 _ZNK23CBytePlainDecompressionIL5EType52EE4readEPvjj=0x08ceed08 _ZN23CBytePlainDecompressionIL5EType52EE6s_readE=0x0982b600 _ZN23CBytePlainDecompressionIL5EType52EE11s_readArrayE=0x0982b60c _ZNK23CBytePlainDecompressionIL5EType53EE4readEPvj=0x08ceeab0 _ZNK23CBytePlainDecompressionIL5EType53EE4readEPvjj=0x08ceeb70 _ZN23CBytePlainDecompressionIL5EType53EE6s_readE=0x0982b5e8 _ZN23CBytePlainDecompressionIL5EType53EE11s_readArrayE=0x0982b5f4 _ZNK23CBytePlainDecompressionIL5EType54EE4readEPvj=0x08cee808 _ZNK23CBytePlainDecompressionIL5EType54EE4readEPvjj=0x08cee950 _ZN23CBytePlainDecompressionIL5EType54EE6s_readE=0x0982b5d0 _ZN23CBytePlainDecompressionIL5EType54EE11s_readArrayE=0x0982b5dc */
#include "COrionDecompression.h"

template void CBytePlainDecompression<Type_UInt8>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_UInt8>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CBytePlainDecompression<Type_UInt16>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_UInt16>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CBytePlainDecompression<Type_UInt32>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_UInt32>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CBytePlainDecompression<Type_UInt64>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_UInt64>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CBytePlainDecompression<Type_Int8>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_Int8>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CBytePlainDecompression<Type_Int16>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_Int16>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CBytePlainDecompression<Type_Int32>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_Int32>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
template void CBytePlainDecompression<Type_Int64>::read(void *memory, unsigned iOffset) const;
template void CBytePlainDecompression<Type_Int64>::read(void *memory, unsigned iOffset, unsigned iAmount) const;
