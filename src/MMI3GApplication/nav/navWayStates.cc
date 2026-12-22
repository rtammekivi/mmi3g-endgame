/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memset=0x0804b7cc */
extern "C" void *memset(void *to, int value, unsigned int size);

struct SWayInfo {
    int m_0;
    int m_4;
    char m_8;
    int m_c[5];
};

struct SWayState {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    unsigned int m_bit0 : 1;
    unsigned int m_bit1 : 1;
    unsigned int m_bit2 : 1;
    unsigned int m_bit3 : 1;
    unsigned int m_bit4 : 1;
    unsigned int m_bit5 : 1;
    unsigned int m_bits6 : 9;
};


void readCurrentWay(SWayInfo *info) __asm__("FUN_082cc188");

void initCurrentWay(SWayInfo *info) __asm__("FUN_082cc1a4");
void initWayState(SWayState *const state) __asm__("FUN_082cc4c4");

void initCurrentWay(SWayInfo *info)
{
    info->m_0 = 0;
    info->m_4 = 0;
    info->m_8 = 0;
    memset(info->m_c, 0, 20);
    readCurrentWay(info);
}

void initWayState(SWayState *const state)
{
    state->m_0 = 0;
    state->m_4 = 0;
    state->m_8 = 0;
    state->m_c = 0;
    state->m_bit0 = 0;
    state->m_bit1 = 0;
    state->m_bit2 = 0;
    state->m_bit3 = 0;
    state->m_bit4 = 0;
    state->m_bit5 = 0;
    state->m_bits6 = 0;
}
