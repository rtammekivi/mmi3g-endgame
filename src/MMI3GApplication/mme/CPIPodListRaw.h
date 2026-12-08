#ifndef CPIPODLISTRAW_H
#define CPIPODLISTRAW_H

#include "CPMediaPlayerPresCtrlDefaultImpl.h"

struct CPIPodSub20 {
    char m_pad0[20];
    int m_20;
};

struct CPIPodSub24 {
    char m_pad0[24];
    int m_24;
};

struct CPIPodObj36 {
    char m_pad0[116];
    CPIPodSub20 m_sub;
    char m_pad140[0x118 - 116 - sizeof(CPIPodSub20)];
    int m_118;
};

struct CPIPodObj40 {
    char m_pad0[124];
    CPIPodSub24 m_sub;
};

struct CPIPodListRaw {
    int samePath() __asm__("FUN_0878834c");
    void setOrder(int order) __asm__("FUN_08788780");
    void changeOrder(int order) __asm__("FUN_08787ea4");

    void onUpdateA(const CMmePlaybackUpdate &u) __asm__("FUN_08789ed0");
    void onUpdateB(const CMmePlaybackUpdate &u) __asm__("FUN_08789988");
    void handleFirst(const CMmePlaybackUpdate &u) __asm__("FUN_08789dac");
    void handleSecond(const CMmePlaybackUpdate &u) __asm__("FUN_0878930c");

    char m_pad0[36];
    CPIPodObj36 *m_36;
    CPIPodObj40 *m_40;
    char m_pad44[4];
    int m_state;
    char m_pad52[44];
    CPFolderPath m_a;
    char m_pad136[200 - 96 - sizeof(CPFolderPath)];
    CPFolderPath m_b;
    int m_order;
    int m_lastOrder;
};

#endif
