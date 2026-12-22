/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: __ashldi3=0x08048cec _ZNK24CFloatPlainDecompressionIL5EType69EE4readEPvj=0x08cead74 _ZNK24CFloatPlainDecompressionIL5EType69EE4readEPvjjj=0x08ceadc6 _ZNK24CFloatPlainDecompressionIL5EType70EE4readEPvj=0x08ceae30 _ZNK24CFloatPlainDecompressionIL5EType70EE4readEPvjjj=0x08ceaf1c */
#include "COrionDecompression.h"

template void CFloatPlainDecompression<Type_Float32>::read(void *memory, unsigned iOffset) const;
template void CFloatPlainDecompression<Type_Float32>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CFloatPlainDecompression<Type_Float64>::read(void *memory, unsigned iOffset) const;
template void CFloatPlainDecompression<Type_Float64>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
