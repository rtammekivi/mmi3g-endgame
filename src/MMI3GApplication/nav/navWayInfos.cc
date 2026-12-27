/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 memset=0x0804b7cc */
extern "C" void *memcpy(void *to, const void *from, unsigned int size);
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
    char m_8[4];
    char m_c[4];
    unsigned int m_bit0 : 1;
    unsigned int m_bit1 : 1;
    unsigned int m_bit2 : 1;
    unsigned int m_bit3 : 1;
    unsigned int m_bit4 : 1;
    unsigned int m_bit5 : 1;
    unsigned int m_bits6 : 9;
};


extern int s_infoTrace[] __asm__("d_09cb7b44");
extern int s_warningTrace[] __asm__("d_09cb7b84");
extern SWayInfo s_wayInfos[] __asm__("d_09cd047c");

extern const char getWeginfoDOutOfRangeInfosCleared[] __asm__("s_09468888");
extern const char setWeginfoDOutOfRangeInfosNotSet[] __asm__("s_094688bc");
extern const char copyWeginfoDDIllegal[] __asm__("s_094688ec");
extern const char copyWeginfoDDSourceIsFromOutsideSet[] __asm__("s_09468908");

void rgTrace(void *context, const char *format, ...) __asm__("FUN_08e832b0");
int wayIndex(int number) __asm__("FUN_082cc1fc") __attribute__((pure));
void clearWayInfo(SWayInfo *info) __asm__("FUN_082cc1dc");
void getWayInfo(SWayInfo *info, int number) __asm__("FUN_082cc214");

void initWayInfo(SWayInfo *info, int number) __asm__("FUN_082cc280");
void setWayInfo(const SWayInfo *info, int number) __asm__("FUN_082cc2c0");
int copyWayInfo(int from, int to) __asm__("FUN_082cc320");
void clearWayState(SWayState *const state) __asm__("FUN_082cc500");

void getWayInfo(SWayInfo *info, int number)
{
    int index = wayIndex(number);
    if (index >= 0) {
        memcpy(info, &s_wayInfos[index], 32);
    } else {
        clearWayInfo(info);
        rgTrace(s_infoTrace, getWeginfoDOutOfRangeInfosCleared, number);
    }
}

void initWayInfo(SWayInfo *info, int number)
{
    info->m_0 = 0;
    info->m_4 = 0;
    info->m_8 = 0;
    memset(info->m_c, 0, 20);
    getWayInfo(info, number);
}

void setWayInfo(const SWayInfo *info, int number)
{
    int index = wayIndex(number);
    if (index >= 0)
        memcpy(&s_wayInfos[index], info, 32);
    else
        rgTrace(s_infoTrace, setWeginfoDOutOfRangeInfosNotSet, number);
}

int copyWayInfo(int from, int to)
{
    int index = wayIndex(to);
    int offset = index;
    if (index < 0) {
        rgTrace(s_warningTrace, copyWeginfoDDIllegal, from, to);
        return 0;
    }
    int fromIndex = wayIndex(from);
    offset *= 32;
    if (fromIndex < 0) {
        rgTrace(s_infoTrace, copyWeginfoDDSourceIsFromOutsideSet, from, to);
        clearWayInfo((SWayInfo *)((char *)s_wayInfos + offset));
        return 1;
    }
    memcpy((char *)s_wayInfos + offset, &s_wayInfos[fromIndex], 32);
    return 1;
}

void clearWayState(SWayState *const state)
{
    state->m_0 = 0;
    state->m_4 = 0;
    state->m_bit0 = 0;
    state->m_bit1 = 0;
    state->m_bit2 = 0;
    state->m_bit3 = 0;
    state->m_bit4 = 0;
    state->m_bit5 = 0;
    state->m_bits6 = 0;
    memset(state->m_8, 0, 4);
    memset(state->m_c, 0, 4);
}
