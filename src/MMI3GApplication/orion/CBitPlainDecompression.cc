/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZNK22CBitPlainDecompressionIL5EType16EE4readEPvj=0x08cf01f2 _ZNK22CBitPlainDecompressionIL5EType16EE4readEPvjjj=0x08cf0270 _ZNK22CBitPlainDecompressionIL5EType32EE4readEPvj=0x08cf00a4 _ZNK22CBitPlainDecompressionIL5EType32EE4readEPvjjj=0x08cf0122 _ZNK22CBitPlainDecompressionIL5EType33EE4readEPvj=0x08cefe88 _ZNK22CBitPlainDecompressionIL5EType33EE4readEPvjjj=0x08ceff74 _ZN22CBitPlainDecompressionIL5EType33EE6s_readE=0x0982b6d8 _ZN22CBitPlainDecompressionIL5EType33EE11s_readArrayE=0x0982b6e4 _ZNK22CBitPlainDecompressionIL5EType34EE4readEPvj=0x08cefc70 _ZNK22CBitPlainDecompressionIL5EType34EE4readEPvjjj=0x08cefd54 _ZN22CBitPlainDecompressionIL5EType34EE6s_readE=0x0982b6c0 _ZN22CBitPlainDecompressionIL5EType34EE11s_readArrayE=0x0982b6cc _ZNK22CBitPlainDecompressionIL5EType48EE4readEPvj=0x08cef3b0 _ZNK22CBitPlainDecompressionIL5EType48EE4readEPvjjj=0x08cef432 _ZNK22CBitPlainDecompressionIL5EType49EE4readEPvj=0x08cef198 _ZNK22CBitPlainDecompressionIL5EType49EE4readEPvjjj=0x08cef284 _ZN22CBitPlainDecompressionIL5EType49EE6s_readE=0x0982b648 _ZN22CBitPlainDecompressionIL5EType49EE11s_readArrayE=0x0982b654 _ZNK22CBitPlainDecompressionIL5EType50EE4readEPvj=0x08ceef78 _ZNK22CBitPlainDecompressionIL5EType50EE4readEPvjjj=0x08cef064 _ZN22CBitPlainDecompressionIL5EType50EE6s_readE=0x0982b630 _ZN22CBitPlainDecompressionIL5EType50EE11s_readArrayE=0x0982b63c */
#include "COrionDecompression.h"

template void CBitPlainDecompression<Type_Bool>::read(void *memory, unsigned iOffset) const;
template void CBitPlainDecompression<Type_Bool>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitPlainDecompression<Type_UInt1>::read(void *memory, unsigned iOffset) const;
template void CBitPlainDecompression<Type_UInt1>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitPlainDecompression<Type_UInt2>::read(void *memory, unsigned iOffset) const;
template void CBitPlainDecompression<Type_UInt2>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitPlainDecompression<Type_UInt4>::read(void *memory, unsigned iOffset) const;
template void CBitPlainDecompression<Type_UInt4>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitPlainDecompression<Type_Int1>::read(void *memory, unsigned iOffset) const;
template void CBitPlainDecompression<Type_Int1>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitPlainDecompression<Type_Int2>::read(void *memory, unsigned iOffset) const;
template void CBitPlainDecompression<Type_Int2>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitPlainDecompression<Type_Int4>::read(void *memory, unsigned iOffset) const;
template void CBitPlainDecompression<Type_Int4>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
