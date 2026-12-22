/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN12CXacAdvFlagsC1Ev=0x08287284 memset=0x0804b7cc */

extern "C" void *memset(void *destination, int value, unsigned size);

struct CXacAdvFlags {
    CXacAdvFlags();
    void set(int flag) __asm__("FUN_08287118");
    int code() __asm__("FUN_0828712c");

    char m_bits;
};

struct CXacAdvice {

    void prepare() __asm__("FUN_08287228");
    void prepareStraight() __asm__("FUN_08287254");
    void prepareSmall() __asm__("FUN_0828726c");

    int m_id;
    char m_value;
    CXacAdvFlags m_flags;
};

struct CXacRouteState {
    int segment() __asm__("FUN_082870fc");
};

struct SXacAdviceEntry {
    char m_id;
    char m_value;
    char m_flags;
};

struct SXacAttribute {
    char m_pad[28];
    int m_flags;
    char m_pad32[68 - 32];
};

class CXacAdviceList {
public:
    void add(CXacAdvice *advice, int segment) __asm__("FUN_08287140");
    void addSide(int isRight) __asm__("FUN_08287a38");
    void addDirection(int direction) __asm__("FUN_08287aac");
    void addTurn(int isRight, int isFlagged) __asm__("FUN_082879a4");
    void addUTurn(int isRight, int isSmall) __asm__("FUN_08287298");
    void addExits(int isRight, int count) __asm__("FUN_082873c0");
    void addAngle(int id, int angle) __asm__("FUN_082874b8");

    int m_kind;
    char m_4;
    char m_advices;
    int m_count;
    SXacAdviceEntry m_entries[29];
};

struct SXacAdviceState {
    char m_pad[140];
    int m_segment;
};

extern CXacRouteState g_adviceRoute __asm__("d_09c9aec4");
extern const char g_adviceDirections[] __asm__("d_0945b994");
extern int g_adviceReady __asm__("d_09a32d30");
extern char g_adviceLock[] __asm__("d_09c9b680");
int xacResetAdviceLock(char *lock) __asm__("FUN_08e88e3c");
int xacFirstAttribute(int segment, int direction, SXacAttribute *attribute) __asm__("FUN_082731a4");
extern char g_adviceTrace[] __asm__("d_09a32f08");
void xacTraceTo(char *trace, const char *format, ...) __asm__("FUN_08e832b0");
extern const char s_noVectorInfo[] __asm__("s_0945b87c");

void xacAddSegmentAdvice(SXacAdviceState *state, CXacAdviceList *list, int value) __asm__("FUN_082877b8");
int xacStartAdvice(int mode) __asm__("FUN_08287b58");

void CXacAdviceList::addSide(int isRight)
{
    CXacAdvice advice;

    memset(&advice, 0, sizeof(advice));
    advice.m_id = 19;
    advice.m_value = isRight ? 0xc0 : 0x40;
    advice.prepare();
    add(&advice, g_adviceRoute.segment());
}

void CXacAdviceList::addDirection(int direction)
{
    CXacAdvice advice;

    memset(&advice, 0, sizeof(advice));
    advice.m_id = 20;
    advice.m_value = g_adviceDirections[direction];
    advice.prepare();
    add(&advice, g_adviceRoute.segment());
}

void CXacAdviceList::addTurn(int isRight, int isFlagged)
{
    CXacAdvice advice;

    memset(&advice, 0, sizeof(advice));
    advice.m_id = 25;
    if (isRight)
        advice.m_value = 0x40;
    else
        advice.m_value = 0xc0;
    advice.prepare();
    if (isFlagged)
        advice.m_flags.set(16);
    add(&advice, g_adviceRoute.segment());
}

void xacAddSegmentAdvice(SXacAdviceState *state, CXacAdviceList *list, int value)
{
    CXacAdvice advice;

    memset(&advice, 0, sizeof(advice));
    advice.m_id = 11;
    advice.m_value = value;
    advice.prepare();
    if (g_adviceRoute.segment())
        list->add(&advice, g_adviceRoute.segment());
    else
        list->add(&advice, state->m_segment);
}

void CXacAdviceList::addAngle(int id, int angle)
{
    CXacAdvice advice;

    angle += 360;
    angle = ((angle * 2 + 22) / 45 & 15) << 4;
    memset(&advice, 0, sizeof(advice));
    advice.m_value = angle;
    advice.m_id = id;
    advice.prepare();
    add(&advice, g_adviceRoute.segment());
}

int xacStartAdvice(int mode)
{
    switch (mode) {
    case 0:
        break;
    case 1:
        if (g_adviceReady >= 0)
            return 1;
        break;
    case 2:
        break;
    default:
        return 0;
    }
    xacResetAdviceLock(g_adviceLock);
    memset(&g_adviceRoute, 0, 1980);
    g_adviceReady = 0;
    return 1;
}

void CXacAdviceList::add(CXacAdvice *advice, int segment)
{
    SXacAttribute attribute;

    if (m_count > 28)
        return;
    char *entry = (char *)&m_entries[m_count];
    *entry++ = advice->m_id;
    *entry++ = advice->m_value;
    *entry = 0;
    if (segment) {
        int error = xacFirstAttribute(segment, 1, &attribute);
        if (error)
            xacTraceTo(g_adviceTrace, s_noVectorInfo, error, segment);
        else if (((attribute.m_flags & 0x1c00) == 0x1400 || !(attribute.m_flags & 0x1c00)) != 0)
            advice->m_flags.set(8);
    }
    *entry = advice->m_flags.code();
    m_count++;
    if (advice->m_id <= 127 && !m_kind)
        m_advices++;
}

void CXacAdviceList::addUTurn(int isRight, int isSmall)
{
    CXacAdvice advice;

    memset(&advice, 0, sizeof(advice));
    if (isRight) {
        advice.m_id = 15;
        advice.m_value = 0xc0;
    } else {
        advice.m_id = 16;
        advice.m_value = 0x40;
    }
    advice.prepare();
    add(&advice, g_adviceRoute.segment());
    memset(&advice, 0, sizeof(advice));
    advice.m_id = 13;
    advice.m_value = 0;
    advice.prepareStraight();
    add(&advice, g_adviceRoute.segment());
    if (isSmall) {
        memset(&advice, 0, sizeof(advice));
        advice.m_id = 129;
        if (isRight)
            advice.m_value = 0xe0;
        else
            advice.m_value = 0x20;
        advice.prepareSmall();
        add(&advice, g_adviceRoute.segment());
    }
    memset(&advice, 0, sizeof(advice));
    if (isRight)
        advice.m_id = 15;
    else
        advice.m_id = 16;
    advice.m_value = 0;
    advice.prepare();
    add(&advice, g_adviceRoute.segment());
}

void CXacAdviceList::addExits(int isRight, int count)
{
    CXacAdvice advice;

    while (--count >= 0) {
        memset(&advice, 0, sizeof(advice));
        advice.m_id = 13;
        advice.m_value = 0;
        add(&advice, g_adviceRoute.segment());
        memset(&advice, 0, sizeof(advice));
        advice.m_id = 129;
        if (isRight)
            advice.m_value = 0xc0;
        else
            advice.m_value = 0x40;
        advice.prepareSmall();
        add(&advice, g_adviceRoute.segment());
    }
    memset(&advice, 0, sizeof(advice));
    if (isRight) {
        advice.m_id = 15;
        advice.m_value = 0xc0;
    } else {
        advice.m_id = 16;
        advice.m_value = 0x40;
    }
    advice.prepare();
    add(&advice, g_adviceRoute.segment());
}
