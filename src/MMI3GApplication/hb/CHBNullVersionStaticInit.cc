/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBVersionC1Eiii=0x08084d2c */
#include "CHBThreadLocalBase.h"

class CHBVersion {
public:
    CHBVersion(int major, int minor, int patch);

    int m_major;
    int m_minor;
    int m_patch;
};

extern CHBVersion nullVersion __asm__("d_09a6b5e8");

void staticInitHBNullVersion(int initialize, int priority) __asm__("FUN_08084db0");

void staticInitHBNullVersion(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        new (&nullVersion) CHBVersion(0, 0, 0);
}
