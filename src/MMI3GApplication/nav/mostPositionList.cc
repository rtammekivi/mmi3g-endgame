/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN11CStreamDataC1Ev=0x09391208 _ZN11CStreamDataC1ERKS_=0x0939121e _ZN15CDirectoryBlockC1Ev=0x0938e908 */
#include "CStreamData.h"

typedef int (*PositionReader)(const char *positions, unsigned size);

int parsePositionList(const char *data, int size, PositionReader read) __asm__("FUN_0938e318");

int parsePositionList(const char *data, int size, PositionReader read)
{
    CStreamData stream;
    stream.open(data, data + size);
    for (;;) {
        CDirectoryBlock block;
        if (!block.read(&stream))
            break;
        if (block.getKind() != CDirectoryBlock::Positions)
            break;
        CStreamData positions(block.getStream());
        const char *start = positions.getStart();
        if (read(start, positions.getAvailable()))
            return 0;
    }
    return 1;
}
