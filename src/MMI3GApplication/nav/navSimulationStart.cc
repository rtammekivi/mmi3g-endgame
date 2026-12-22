/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
struct SSimulation {
    int m_0;
    int m_state;
    int m_8;
    int m_length;
    int m_mode;
    signed char m_isStarted;
};
struct CSimulation {
    SSimulation *m_state;
};

extern const char s_isStepDisabled __asm__("d_09a5b282");

extern const char simAnfahrtBeschraenktStepBack[] __asm__("s_09467444");

void clearFlags(int *flags) __asm__("FUN_082c20f0");
void setFlag(int *flags, int flag) __asm__("FUN_082c2102");
int hasFlags(const int *flags) __asm__("FUN_082c2116");
int hasFlag(const int *flags, int flag) __asm__("FUN_082c2126");
int indexBefore(void *route, int index, int length) __asm__("FUN_08298d5c");
int wayKindAt(void *route, int index) __asm__("FUN_08298840");
int isRampAt(void *route, int index) __asm__("FUN_082984fc");
int isTunnelAt(void *route, int index) __asm__("FUN_08298480");
int lengthAt(void *route, int index) __asm__("FUN_0829899c");
int passedLength(void *route) __asm__("FUN_08297408");
void traceSimulation(CSimulation *self, const char *text) __asm__("FUN_082c1f50");

void limitStart(CSimulation *self, void *route, int index, int first) __asm__("FUN_082c213c");

void limitStart(CSimulation *self, void *route, int index, int first)
{
    if (self->m_state->m_isStarted || s_isStepDisabled)
        return;
    int flags;
    clearFlags(&flags);
    switch (self->m_state->m_state) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 14:
        self->m_state->m_isStarted = 1;
        return;
    case -3:
    case -2:
    case -1:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        setFlag(&flags, 4);
        break;
    case 9:
    case 10:
    case 15:
    case 16:
        setFlag(&flags, 4);
        setFlag(&flags, 1);
        break;
    case 11:
        setFlag(&flags, 4);
        setFlag(&flags, 1);
        setFlag(&flags, 2);
        setFlag(&flags, 8);
        break;
    }
    if (!hasFlags(&flags)) {
        self->m_state->m_isStarted = 1;
        return;
    }
    int i = indexBefore(route, index, 50);
    int start = i;
    while ((hasFlag(&flags, 1) && wayKindAt(route, i) == 7) || (hasFlag(&flags, 2) && wayKindAt(route, i) == 6)
        || (hasFlag(&flags, 4) && isRampAt(route, i)) || (hasFlag(&flags, 2) && isTunnelAt(route, i))) {
        i--;
        if (i < first)
            break;
    }
    self->m_state->m_isStarted = 1;
    if (i != start) {
        self->m_state->m_length = lengthAt(route, i) - passedLength(route) + 50;
        self->m_state->m_mode = 2;
        traceSimulation(self, simAnfahrtBeschraenktStepBack);
        self->m_state->m_isStarted = 2;
    }
}
