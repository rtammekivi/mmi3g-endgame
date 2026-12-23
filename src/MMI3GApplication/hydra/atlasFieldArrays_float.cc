/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-implicit-templates -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __floatdisf=0x093cab40 _Z14readValueArrayIxfEvPKcijPKvjPvi=0x092494a4 _Z15readLookupArrayIhxfEvPKcijPKvjPvi=0x092496b8 _Z15readLookupArrayItxfEvPKcijPKvjPvi=0x092498ec __fpscr_values=0x09a61230 _Z12readBitArrayImLi1EfEvPKcijPKvjPvi=0x09249154 _Z12readBitArrayIjLi1EfEvPKcijPKvjPvi=0x092491a8 _Z12readBitArrayIjLi2EfEvPKcijPKvjPvi=0x092491fc _Z12readBitArrayIjLi4EfEvPKcijPKvjPvi=0x09249250 _Z12readBitArrayIiLi2EfEvPKcijPKvjPvi=0x09249384 _Z12readBitArrayIiLi4EfEvPKcijPKvjPvi=0x092493cc _Z15readLookupArrayIhmfEvPKcijPKvjPvi=0x09249524 _Z15readLookupArrayIhhfEvPKcijPKvjPvi=0x09249564 _Z15readLookupArrayIhtfEvPKcijPKvjPvi=0x0924959c _Z15readLookupArrayIhjfEvPKcijPKvjPvi=0x092495d4 _Z15readLookupArrayIhafEvPKcijPKvjPvi=0x09249614 _Z15readLookupArrayIhsfEvPKcijPKvjPvi=0x09249648 _Z15readLookupArrayIhifEvPKcijPKvjPvi=0x09249680 _Z15readLookupArrayItmfEvPKcijPKvjPvi=0x09249758 _Z15readLookupArrayIthfEvPKcijPKvjPvi=0x09249798 _Z15readLookupArrayIttfEvPKcijPKvjPvi=0x092497d0 _Z15readLookupArrayItjfEvPKcijPKvjPvi=0x09249808 _Z15readLookupArrayItafEvPKcijPKvjPvi=0x09249848 _Z15readLookupArrayItsfEvPKcijPKvjPvi=0x0924987c _Z15readLookupArrayItifEvPKcijPKvjPvi=0x092498b4 */
#include "atlasFieldArrays.h"

template void readBitArray<AtlasBool, 1, float>(ATLAS_ARRAY_PARAMETERS);
template void readBitArray<unsigned, 1, float>(ATLAS_ARRAY_PARAMETERS);
template void readBitArray<unsigned, 2, float>(ATLAS_ARRAY_PARAMETERS);
template void readBitArray<unsigned, 4, float>(ATLAS_ARRAY_PARAMETERS);
template void readBitArray<int, 2, float>(ATLAS_ARRAY_PARAMETERS);
template void readBitArray<int, 4, float>(ATLAS_ARRAY_PARAMETERS);
template void readValueArray<long long, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, AtlasBool, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, unsigned char, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, unsigned short, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, unsigned, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, signed char, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, short, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, int, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned char, long long, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, AtlasBool, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, unsigned char, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, unsigned short, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, unsigned, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, signed char, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, short, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, int, float>(ATLAS_ARRAY_PARAMETERS);
template void readLookupArray<unsigned short, long long, float>(ATLAS_ARRAY_PARAMETERS);
