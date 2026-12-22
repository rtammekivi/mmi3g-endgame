/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CXacAdvFlagsC1Ev=0x08287284 memset=0x0804b7cc */

extern "C" void *memset(void *destination, int value, unsigned size);

struct CXacAdvFlags {
    CXacAdvFlags();
    void set(int flag) __asm__("FUN_08287118");

    char m_bits;
};

struct CXacAdvice {
    void prepare() __asm__("FUN_08287228");
    void prepareSmall() __asm__("FUN_0828726c");

    int m_id;
    char m_value;
    CXacAdvFlags m_flags;
};

struct CXacRouteState {
    int segment() __asm__("FUN_082870fc");
};

class CXacAdviceList {
public:
    void add(CXacAdvice *advice, int segment) __asm__("FUN_08287140");
};

extern CXacRouteState g_adviceRoute __asm__("d_09c9aec4");

extern char g_isRoundaboutMirrored __asm__("d_098749b8");
int xacGetExits(int direction, int segment, int *exits, short *taken, short *entry,
                int isMirrored) __asm__("FUN_082c0d30");

void xacAddRoundabout(int direction, int segment, CXacAdviceList *list, int isRight,
                      int withExits) __asm__("FUN_0828880c");

void xacAddRoundabout(int direction, int segment, CXacAdviceList *list, int isRight, int withExits)
{
    short taken;
    short entry;
    CXacAdvice advice;
    int exits;
    if (g_isRoundaboutMirrored)
        xacGetExits(direction, segment, &exits, &taken, &entry, 1);
    else
        xacGetExits(direction, segment, &exits, &taken, &entry, 0);
    memset(&advice, 0, sizeof(advice));
    if (!direction)
        advice.m_id = 24;
    else
        advice.m_id = 23;
    advice.m_value = taken << 4;
    advice.prepare();
    list->add(&advice, g_adviceRoute.segment());
    if (withExits) {
        if (entry >= 0) {
            memset(&advice, 0, sizeof(advice));
            advice.m_id = 129;
            advice.prepareSmall();
            advice.m_value = entry << 4;
            advice.m_flags.set(128);
            list->add(&advice, g_adviceRoute.segment());
        }
        memset(&advice, 0, sizeof(advice));
        advice.m_id = 129;
        advice.prepareSmall();
        for (short i = 0; i < 16; i++) {
            if (i != entry && (exits >> i) & 1) {
                advice.m_value = i << 4;
                list->add(&advice, g_adviceRoute.segment());
            }
        }
    }
}
