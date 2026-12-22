/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/orion */
/* asmtree-syms: __ashldi3=0x08048cec __lshrdi3=0x093caae0 _ZNK22CFloatBitDecompressionIL5EType69EE4readEPvj=0x08ceb118 _ZNK22CFloatBitDecompressionIL5EType69EE4readEPvjjj=0x08ceb184 _ZNK22CFloatBitDecompressionIL5EType70EE4readEPvj=0x08ceb208 _ZNK22CFloatBitDecompressionIL5EType70EE4readEPvjjj=0x08ceb320 */
#include "COrionDecompression.h"

template void CFloatBitDecompression<Type_Float32>::read(void *memory, unsigned iOffset) const;
template void CFloatBitDecompression<Type_Float32>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
template void CFloatBitDecompression<Type_Float64>::read(void *memory, unsigned iOffset) const;
template void CFloatBitDecompression<Type_Float64>::read(void *memory, unsigned iOffset, unsigned iAmount, unsigned iDistance) const;
