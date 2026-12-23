/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
#include "CBlockIterator.h"

void CBlockIterator::readPackedPoint(int &x, int &y)
{
    unsigned char first = readUInt8();
    unsigned char second = readUInt8();
    unsigned char third = readUInt8();
    x = (first << 4) + (second >> 4);
    y = third + ((second & 15) << 8);
}
