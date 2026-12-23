/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-omit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBXimStreams.h"

inline void fill(unsigned *first, unsigned *last, unsigned value)
{
    while (!(last == first))
        *first++ = value;
}

void CHBMaskOnlyAlphaStream::read(unsigned *out, unsigned count, unsigned opaque)
{
    if (out) {
        fill(out, out + count, 255u);
        CHBMaskedAlphaStream::read(out, count, opaque);
    }
}
