/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CXacAdvFlagsC1Ev=0x08287284 memset=0x0804b7cc */

extern "C" void *memset(void *destination, int value, unsigned size);

struct CXacAdvFlags {
    CXacAdvFlags();
    void set(int flag) __asm__("FUN_08287118");

    char m_bits;
};

struct CXacAdvice {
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
    void addCircle(int angle) __asm__("FUN_08287558");
    void addStraight(int angle) __asm__("FUN_082875c4");
};

struct SXacJunction {
    char m_pad0[76];
    unsigned m_exits;
};

extern CXacRouteState g_adviceRoute __asm__("d_09c9aec4");
extern char g_hasDetailedExits __asm__("d_098749b9");
extern char g_hasSmallExits __asm__("d_098749ba");
void xacGetJunctionTurns(SXacJunction *junction, int *turns, int *smallTurns, short *count,
                         int withAll) __asm__("FUN_082c09dc");
int xacHasTurn(SXacJunction *junction, int turns, int angle) __asm__("FUN_082c08dc");

void xacAddRoundaboutExits(SXacJunction *junction, CXacAdviceList *list, int isRight, int angle) __asm__("FUN_08288994");

static inline int hasExit(unsigned code) 
{
    return code & 15;
}

static inline unsigned nextExit(unsigned code) 
{
    return code >> 4;
}

void xacAddRoundaboutExits(SXacJunction *junction, CXacAdviceList *list, int isRight, int angle)
{
    short count;
    CXacAdvice advice;
    int turns;
    int smallTurns;

    xacGetJunctionTurns(junction, &turns, &smallTurns, &count, 0);
    if (isRight)
        angle = 256 - angle;
    if (g_hasDetailedExits) {
        int exits = 0;
        unsigned code = junction->m_exits;
        unsigned rest = code;
        while (hasExit(rest)) {
            rest = nextExit(rest);
            exits++;
        }
        code = junction->m_exits;
        while (exits > 2) {
            exits--;
            code >>= 4;
        }
        for (; exits; exits--) {
            list->addStraight(0);
            advice.m_id = 129;
            advice.prepareSmall();
            advice.m_value = 0xc0;
            if (code & 1) {
                list->add(&advice, g_adviceRoute.segment());
            } else if (g_hasSmallExits && (code >> 2 & 1)) {
                advice.m_flags.set(2);
                list->add(&advice, g_adviceRoute.segment());
            }
            advice.prepareSmall();
            advice.m_value = 0x40;
            if (code >> 1 & 1) {
                list->add(&advice, g_adviceRoute.segment());
            } else if (g_hasSmallExits && (code >> 3 & 1)) {
                advice.m_flags.set(2);
                list->add(&advice, g_adviceRoute.segment());
            }
            code >>= 4;

        }
    } else if (count) {
        memset(&advice, 0, sizeof(advice));
        advice.m_id = 129;
        if (count > 2)
            count = 2;
        while (--count != -1) {
            list->addStraight(0);
            advice.m_value = (unsigned char)isRight ? 0xc0 : 0x40;
            list->add(&advice, g_adviceRoute.segment());
        }
    }
    list->addCircle(angle);
    memset(&advice, 0, sizeof(advice));
    advice.m_id = 129;
    if (turns) {
        for (int i = 32; i <= 255; i += 32) {
            if (i == 128)
                continue;
            if (!xacHasTurn(junction, turns, i))
                continue;
            advice.prepareSmall();
            if (xacHasTurn(junction, smallTurns, i))
                advice.m_flags.set(2);
            advice.m_value = i;
            list->add(&advice, g_adviceRoute.segment());
        }
    }
}
