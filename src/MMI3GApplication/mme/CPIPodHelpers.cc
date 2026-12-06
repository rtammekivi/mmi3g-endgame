/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN16CPMediaSourceKeyC1Ev=0x091825b2 _ZN16CPMediaSourceKeyD1Ev=0x091825ec */
#include "CPMediaSubCtrl.h"

struct CPIPodPair {
    int m_0;
    int m_4;
};

struct CPIPodIdCounter {
    void next() __asm__("FUN_08787e18");
    int m_value;
};

struct CPIPodCountdown {
    void decrement() __asm__("FUN_0878c520");
    int m_value;
};

struct CPIPodSubItem {
    int m_0;
    int m_4;
};

struct CPIPodPlayerState {
    CPMediaSourceKey folderInfo() __asm__("FUN_0878a44c");
    int isIdle() __asm__("FUN_0878c498");

    char m_pad0[8];
    int m_8;
    int m_12;
    int m_16;
    char m_pad20[0x17c - 20];
    char m_pad17c[12];
    int m_hasItem;
    CPIPodSubItem *m_item;
};

void CPIPodIdCounter::next()
{
    if (m_value == 0xfffffe)
        m_value = 2;
    else
        m_value++;
}

void CPIPodCountdown::decrement()
{
    int v = m_value;
    if (v > 0)
        v--;
    else
        v = 0;
    m_value = v;
}

CPMediaSourceKey CPIPodPlayerState::folderInfo()
{
    CPMediaSourceKey info;
    info.m_8 = m_16;
    *(CPIPodPair *)&info = *(CPIPodPair *)&m_8;
    return info;
}

int CPIPodPlayerState::isIdle()
{
    if (m_hasItem == 0 || m_item->m_4 != 3)
        return 1;
    return 0;
}
