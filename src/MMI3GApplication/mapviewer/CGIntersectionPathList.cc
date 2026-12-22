/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyI14CGManeuverPartEvPT_PKS1_i=0x080c16b0 _ZN7CHBListI14CGManeuverPartE6insertEiiPKS0_=0x080c172c */
#include "CHBList.h"

struct CGManeuverPart {
    CGManeuverPart()
        : m_id(0), m_4(0), m_8(0), m_c(0), m_10(0), m_14(0), m_18(0), m_1c(0), m_20(1), m_24(1), m_28(1), m_2c(1)
    {
    }
    CGManeuverPart &operator=(const CGManeuverPart &other) __asm__("FUN_08d31916");

    unsigned short m_id;
    int m_4;
    unsigned short m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
};

template void CHBList<CGManeuverPart>::insert(int index, int n, const CGManeuverPart *values);
