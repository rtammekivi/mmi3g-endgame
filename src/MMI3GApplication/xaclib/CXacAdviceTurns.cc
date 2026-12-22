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

extern char g_isLaneMirrored __asm__("d_098749b7");
int xacGetTurns(int direction, int segment, short *angles, int *flags, int size,
                int isMirrored) __asm__("FUN_082c0f90");

int xacAddTurns(int direction, int segment, CXacAdviceList *list, int isRight, int withOthers) __asm__("FUN_08288674");

int xacAddTurns(int direction, int segment, CXacAdviceList *list, int isRight, int withOthers)
{
    short angles[14];
    int flags[14];
    CXacAdvice advice;
    short count = xacGetTurns(direction, segment, angles, flags, 14, g_isLaneMirrored != 0);
    if (count <= 0)
        return 0;
    memset(&advice, 0, sizeof(advice));
    switch ((direction != 0) * 2 + (isRight != 0)) {
    case 0:
        advice.m_id = 22;
        break;
    case 1:
        advice.m_id = 27;
        break;
    case 2:
        advice.m_id = 21;
        break;
    case 3:
        advice.m_id = 26;
        break;
    default:
        return 0;
    }
    advice.m_value = angles[0];
    advice.prepare();
    list->add(&advice, g_adviceRoute.segment());
    if (withOthers) {
        memset(&advice, 0, sizeof(advice));
        advice.m_id = 129;
        for (short i = 1; i < count; i++) {
            advice.prepareSmall();
            short j;
            for (j = 1; j < i; j++) {
                if (angles[j] == angles[i])
                    break;
            }
            if (j == i) {
                advice.m_value = angles[i];
                if (flags[i])
                    advice.m_flags.set(2);
                list->add(&advice, g_adviceRoute.segment());
            }
        }
    }
    return 1;
}
