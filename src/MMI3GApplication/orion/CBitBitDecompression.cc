/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: _ZNK20CBitBitDecompressionIL5EType16EE4readEPvj=0x08cee6a0 _ZNK20CBitBitDecompressionIL5EType16EE4readEPvjjj=0x08cee72e _ZNK20CBitBitDecompressionIL5EType32EE4readEPvj=0x08cee538 _ZNK20CBitBitDecompressionIL5EType32EE4readEPvjjj=0x08cee5c6 _ZNK20CBitBitDecompressionIL5EType33EE4readEPvj=0x08cee2f4 _ZNK20CBitBitDecompressionIL5EType33EE4readEPvjjj=0x08cee3f8 _ZN20CBitBitDecompressionIL5EType33EE6s_readE=0x0982b5b8 _ZN20CBitBitDecompressionIL5EType33EE11s_readArrayE=0x0982b5c4 _ZNK20CBitBitDecompressionIL5EType34EE4readEPvj=0x08cee0b0 _ZNK20CBitBitDecompressionIL5EType34EE4readEPvjjj=0x08cee1b4 _ZN20CBitBitDecompressionIL5EType34EE6s_readE=0x0982b5a0 _ZN20CBitBitDecompressionIL5EType34EE11s_readArrayE=0x0982b5ac _ZNK20CBitBitDecompressionIL5EType48EE4readEPvj=0x08ced70c _ZNK20CBitBitDecompressionIL5EType48EE4readEPvjjj=0x08ced7a0 _ZNK20CBitBitDecompressionIL5EType49EE4readEPvj=0x08ced4c8 _ZNK20CBitBitDecompressionIL5EType49EE4readEPvjjj=0x08ced5cc _ZN20CBitBitDecompressionIL5EType49EE6s_readE=0x0982b528 _ZN20CBitBitDecompressionIL5EType49EE11s_readArrayE=0x0982b534 _ZNK20CBitBitDecompressionIL5EType50EE4readEPvj=0x08ced284 _ZNK20CBitBitDecompressionIL5EType50EE4readEPvjjj=0x08ced388 _ZN20CBitBitDecompressionIL5EType50EE6s_readE=0x0982b510 _ZN20CBitBitDecompressionIL5EType50EE11s_readArrayE=0x0982b51c */
#include "COrionDecompression.h"

template void CBitBitDecompression<Type_Bool>::read(void *memory, unsigned iOffset) const;
template void CBitBitDecompression<Type_Bool>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitBitDecompression<Type_UInt1>::read(void *memory, unsigned iOffset) const;
template void CBitBitDecompression<Type_UInt1>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitBitDecompression<Type_UInt2>::read(void *memory, unsigned iOffset) const;
template void CBitBitDecompression<Type_UInt2>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitBitDecompression<Type_UInt4>::read(void *memory, unsigned iOffset) const;
template void CBitBitDecompression<Type_UInt4>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitBitDecompression<Type_Int1>::read(void *memory, unsigned iOffset) const;
template void CBitBitDecompression<Type_Int1>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitBitDecompression<Type_Int2>::read(void *memory, unsigned iOffset) const;
template void CBitBitDecompression<Type_Int2>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CBitBitDecompression<Type_Int4>::read(void *memory, unsigned iOffset) const;
template void CBitBitDecompression<Type_Int4>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
