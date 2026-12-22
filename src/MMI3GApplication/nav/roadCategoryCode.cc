/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CRoadFlagsC1Ev=0x08289b7c */
#include "CRGSegInfo.h"

class CRoadFlags {
public:
    CRoadFlags();
    void operator=(const unsigned short &flags) __asm__("FUN_08289b8e");
    int has(unsigned short flag) const __asm__("FUN_08289ba0");

    unsigned short m_flags;
};

unsigned short roadFlags(unsigned int id) __asm__("FUN_08edb928");
int roadCategoryCode(CRGSegInfo *segment, int isTown) __asm__("FUN_082969c8");

int roadCategoryCode(CRGSegInfo *segment, int isTown)
{
    unsigned int id = segment->id();
    if (id <= 3)
        return 0;
    CRoadFlags flags;
    flags = roadFlags(id);
    if (flags.has(1) || flags.has(256) || flags.has(16))
        return isTown ? 3 : 2;
    if (flags.has(2))
        return isTown ? 7 : 6;
    if (flags.has(4) || flags.has(512))
        return isTown ? 5 : 4;
    if (flags.has(1024))
        return 128;
    if (flags.has(8))
        return 129;
    return 0;
}
